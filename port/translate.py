"""Turn the Lattice C sources into C that modern compilers build.

Usage:
    python port/translate.py [-v] [m68k] [l68k] [lib]

    -v    show the places where the sources call functions in odd ways

Only needed after a change in src/. It reads src/ and writes port/code/, which
build.bat compiles. Needs Python with pycparser, and GCC on the PATH.

The programs were written for a compiler with a 16-bit int and 4-byte
segmented pointers, and they depend on both. A modern compiler would accept
most of the code and get different answers. So this script reads the sources
with pycparser and writes the same code again with every rule spelled out:

- int is 16 bits, long is 32 bits, and results are cut to those sizes.
- 0x8000 to 0xFFFF are negative ints, as in Lattice C 3.10.
- Pointers are 4 bytes everywhere, also in a 64-bit program. The runtime
  keeps all memory below 4 GB.
- The assembler and the linker were compiled with -s, so their pointers are
  added and compared on the low 16 bits only. The runtime gives every block
  its own 64 KB, which takes the place of a segment.
- Calls pass 16-bit words when the argument types don't fit the parameters.
- Global names count for 8 characters.

Each rule was checked by compiling small tests with the original compiler.
"""

import glob
import os
import re
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor

from pycparser import c_ast, c_parser

PORT = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(PORT)

NAMES = ("m68k", "l68k", "lib")

I8 = ("i8",)
U8 = ("u8",)
I16 = ("i16",)
U16 = ("u16",)
I32 = ("i32",)
U32 = ("u32",)
F32 = ("f32",)
F64 = ("f64",)
VOID = ("void",)

SIZES = {"i8": 1, "u8": 1, "i16": 2, "u16": 2, "i32": 4, "u32": 4, "f32": 4, "f64": 8}
SMALL = ("i8", "u8")
INTEGERS = ("i8", "u8", "i16", "u16", "i32", "u32")

# parenreg ends without a return, and its callers get what its last statement
# left in AX. That is the value it stored in g_count
LEFTOVERS = {"parenreg": "g_count"}

ESCAPES = {"n": 10, "t": 9, "r": 13, "f": 12, "b": 8, "v": 11, "a": 7}


class Options:
    """What differs between the programs."""

    def __init__(self, name):
        self.name = name
        self.near = name != "lib"  # -s, pointers work on the low 16 bits
        self.char = U8 if name == "lib" else I8  # -cu
        self.pack = 1 if name == "lib" else 2


def save(path, text):
    """Write a file only when it changes, so nothing is compiled twice."""
    data = text.encode("latin-1")
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read() == data:
                return
    with open(path, "wb") as f:
        f.write(data)


def indent(lines):
    """Join the lines of a file, with the blocks indented."""
    out = []
    depth = 0
    for line in lines:
        text = line.strip()
        depth -= text.startswith("}")
        out.append("    " * depth + text)
        depth += text.endswith("{")
    return "\n".join(out)


class TranslateError(Exception):
    pass


def ptr(base):
    return ("ptr", base)


def is_ptr(t):
    return t[0] == "ptr"


def is_int(t):
    return t[0] in INTEGERS


def link_name(name):
    """Lattice keeps 8 characters of a global name."""
    return "x_" + name[:8].lower()


def read_layout(name):
    """Offsets of the variables of a program, by their names in the C files."""
    path = os.path.join(PORT, "layout", name + ".txt")
    with open(path, encoding="utf-8") as f:
        rows = [line.split() for line in f if not line.startswith("#")]
    return {link_name(symbol) if symbol[0] != "(" else symbol: int(at, 16) for at, symbol in rows}


def unescape(text):
    """Bytes of a C string or character body."""
    out = []
    i = 0
    while i < len(text):
        c = text[i]
        if c != "\\":
            out += c.encode("latin-1")
            i += 1
            continue
        i += 1
        c = text[i]
        if c in "01234567":
            m = re.match("[0-7]{1,3}", text[i:])
            out.append(int(m[0], 8) & 0xFF)
            i += len(m[0])
        elif c == "x":
            m = re.match("[0-9a-fA-F]{1,2}", text[i + 1 :])
            out.append(int(m[0], 16))
            i += 1 + len(m[0])
        else:
            out.append(ESCAPES.get(c, ord(c)))
            i += 1
    return out


def preprocess(path, options):
    """Run the C preprocessor and add the ints that old C leaves out."""
    command = [
        "gcc", "-E", "-undef", "-nostdinc", "-std=gnu89",
        "-I" + os.path.join(PORT, "include"),
        "-I" + os.path.join(ROOT, "src", options.name),
        "-I" + os.path.join(ROOT, "src", "common"),
        path,
    ]  # fmt: skip
    result = subprocess.run(command, capture_output=True, text=True, encoding="latin-1")
    if result.returncode:
        raise TranslateError(result.stderr)
    text = result.stdout.replace("\x1a", "")
    types = r"(struct|union|char|int|long|short|unsigned|void|double|float)\b"
    text = re.sub(
        r"(?m)^extern (?!%s)(\**\w+\s*[\[(,;=])" % types, r"extern int \2", text
    )
    text = re.sub(r"(?m)^static (?!%s)(\w+\()" % types, r"static int \2", text)
    text = re.sub(r"(?m)^(\w+\([^;{}\n]*\)?;?)$", r"int \1", text)
    return text


def parse(path, options):
    return c_parser.CParser().parse(preprocess(path, options), path)


class Runtime:
    """Signatures of the runtime, read from runtime/runtime.h."""

    def __init__(self):
        self.functions = {}
        self.data = set()
        with open(os.path.join(PORT, "runtime", "runtime.h"), encoding="utf-8") as f:
            text = f.read()
        for m in re.finditer(r"(?m)^(\w+) (x_\w+)\((.*)\);", text):
            params = []
            varargs = False
            for p in m[3].split(","):
                p = p.strip()
                if p == "void":
                    continue
                if p == "const u16 *words":
                    varargs = True
                    continue
                params.append(self.kind(p.split()[0]))
            self.functions[m[2]] = (self.kind(m[1]), params, varargs)
        for m in re.finditer(r"(?m)^extern \w+ (x_\w+)", text):
            self.data.add(m[1])

    @staticmethod
    def kind(name):
        return ptr(I8) if name == "ptr" else (name,)


class E:
    """A translated expression."""

    def __init__(self, code, type_, effect=False, call=False, value=None):
        self.code = code
        self.type = type_
        self.effect = effect
        self.call = call
        self.value = value


class Module:
    def __init__(self, program, path, tree):
        self.program = program
        self.options = program.options
        self.path = path
        self.name = os.path.splitext(os.path.basename(path))[0]
        self.tree = tree
        self.structs = {}
        self.typedefs = {}
        self.globals = {}
        self.scopes = []
        self.strings = {}
        self.out = []
        self.protos = {}
        self.data = {}
        self.setup = []
        self.function = None
        self.counter = 0

    # Types

    def note(self, node, text):
        where = "%s:%s" % (self.name, node.coord.line if node is not None else "?")
        self.program.notes.append("%s %s" % (where, text))

    def base_type(self, names):
        names = [n for n in names if n != "register"]
        if len(names) == 1 and names[0] in self.typedefs:
            return self.typedefs[names[0]]
        unsigned = "unsigned" in names
        if "void" in names:
            return VOID
        if "double" in names:
            return F64
        if "float" in names:
            return F32
        if "char" in names:
            return U8 if unsigned else self.options.char
        if "long" in names:
            return U32 if unsigned else I32
        return U16 if unsigned else I16

    def type_of(self, node):
        kind = type(node)
        if kind is c_ast.TypeDecl or kind is c_ast.Typename or kind is c_ast.Decl:
            return self.type_of(node.type)
        if kind is c_ast.IdentifierType:
            return self.base_type(node.names)
        if kind is c_ast.PtrDecl:
            return ptr(self.type_of(node.type))
        if kind is c_ast.ArrayDecl:
            n = None
            if node.dim is not None:
                n = self.constant(node.dim)
            return ("arr", self.type_of(node.type), n)
        if kind is c_ast.FuncDecl:
            return ("func", self.type_of(node.type))
        if kind in (c_ast.Struct, c_ast.Union):
            return self.struct_type(node, kind is c_ast.Union)
        raise TranslateError("type %s" % kind.__name__)

    def struct_type(self, node, union):
        name = node.name
        if name is None:
            self.counter += 1
            name = "anon%d" % self.counter
            node.name = name
        if node.decls is not None and name not in self.structs:
            members = {}
            self.structs[name] = (union, members)
            for d in node.decls:
                members[d.name] = self.type_of(d.type)
            word = "union" if union else "struct"
            self.out.append("%s S_%s {" % (word, name))
            at = 0
            for m, t in members.items():
                gap = -at % self.align(t)
                if gap and not union:
                    self.out.append("    u8 pad%d[%d];" % (at, gap))
                    at += gap
                self.out.append("    %s;" % self.declare(t, "m_" + m))
                at += self.size(t)
            size = self.size(("struct", name))
            if at != size and not union:
                self.out.append("    u8 pad%d[%d];" % (at, size - at))
            self.out.append("};")
            self.out.append(
                '_Static_assert(sizeof(%s S_%s) == %d, "layout");' % (word, name, size)
            )
        return ("struct", name)

    def align(self, t):
        if t[0] == "arr":
            return self.align(t[1])
        if t[0] == "struct":
            return max([self.align(m) for m in self.structs[t[1]][1].values()] + [1])
        return min(self.options.pack, self.size(t))

    def size(self, t):
        kind = t[0]
        if kind in SIZES:
            return SIZES[kind]
        if kind == "ptr":
            return 4
        if kind == "arr":
            return self.size(t[1]) * t[2]
        if kind == "struct":
            union, members = self.structs[t[1]]
            total = 0
            for m in members.values():
                if union:
                    total = max(total, self.size(m))
                else:
                    a = self.align(m)
                    total = (total + a - 1) // a * a + self.size(m)
            a = self.align(t)
            return (total + a - 1) // a * a
        raise TranslateError("size of %s" % (t,))

    def ctype(self, t):
        kind = t[0]
        if kind == "ptr":
            return "ptr"
        if kind == "struct":
            word = "union" if self.structs[t[1]][0] else "struct"
            return "%s S_%s" % (word, t[1])
        return kind

    def declare(self, t, name):
        if t[0] == "arr":
            return self.declare(t[1], "%s[%s]" % (name, "" if t[2] is None else t[2]))
        return "%s %s" % (self.ctype(t), name)

    # Expressions

    def constant(self, node):
        e = self.expr(node)
        if e.value is None:
            raise TranslateError("not constant at %s" % node.coord)
        return e.value

    def number(self, value, t):
        return E(str(value) if value >= 0 else "(%d)" % value, t, value=value)

    def wrap(self, value, t):
        bits = SIZES[t[0]] * 8
        value &= (1 << bits) - 1
        if t[0][0] == "i" and value >> (bits - 1):
            value -= 1 << bits
        return value

    def promote(self, t):
        if t == I8:
            return I16
        if t == U8:
            return U16
        if t == F32:
            return F64
        return t

    def common(self, a, b):
        a = self.promote(a)
        b = self.promote(b)
        for t in (F64, U32, I32, U16):
            if t in (a, b):
                return t
        return I16

    def lookup(self, name):
        for scope in reversed(self.scopes):
            if name in scope:
                return scope[name]
        return self.globals.get(name)

    def rvalue(self, node):
        """Value of an expression, arrays and functions as their address."""
        e = self.expr(node)
        return self.decay(e)

    def decay(self, e):
        if e.type[0] == "arr":
            return E("AD(%s)" % e.code, ptr(e.type[1]), e.effect, e.call)
        if e.type[0] == "func":
            return E("FN(%s)" % e.code, ptr(e.type), e.effect, e.call)
        return e

    def cast(self, e, t):
        """Convert a value to a type."""
        e = self.decay(e)
        if e.type == t or t == VOID:
            return e
        if t[0] == "struct":
            return e
        if e.value is not None and is_int(t):
            v = self.wrap(e.value, t)
            return self.number(v, t)
        if is_ptr(t):
            if is_ptr(e.type):
                return E(e.code, t, e.effect, e.call, e.value)
            if e.value == 0:
                return self.number(0, t)
            return E("(ptr)(%s)" % e.code, t, e.effect, e.call)
        return E("(%s)(%s)" % (self.ctype(t), e.code), t, e.effect, e.call)

    def add(self, p, index, sign, node):
        """Pointer plus or minus a number of elements."""
        size = self.size(p.type[1])
        i = self.decay(index)
        effect = p.effect or i.effect
        call = p.call or i.call
        if i.value is not None:
            off = str(i.value * size * sign)
        else:
            i = self.cast(i, self.promote(i.type))
            off = i.code
            if self.options.near:
                if size != 1:
                    off = "(%s) * %d" % (off, size)
            elif size != 1:
                t = self.common(i.type, I16)
                off = "(%s)((%s) * %d)" % (t[0], off, size)
            if sign < 0:
                off = "-(%s)" % off
        macro = "NEAR" if self.options.near else "FAR"
        return E("%s(%s, %s)" % (macro, p.code, off), p.type, effect, call)

    def deref(self, p):
        t = p.type[1]
        if t[0] == "func":
            return E(p.code, t, p.effect, p.call)
        if t[0] == "arr":
            inner = self.declare(t[1], "(*)[%s]" % (1 if t[2] is None else t[2]))
            return E("(*(%s)A(%s))" % (inner, p.code), t, p.effect, p.call)
        return E("(*(%s *)A(%s))" % (self.ctype(t), p.code), t, p.effect, p.call)

    def expr(self, node):
        method = getattr(self, "x_" + type(node).__name__, None)
        if method is None:
            raise TranslateError(
                "expression %s at %s" % (type(node).__name__, node.coord)
            )
        return method(node)

    def x_Constant(self, node):
        if node.type == "string":
            return self.string(node.value)
        if node.type == "char":
            data = unescape(node.value[1:-1])
            v = data[0]
            if self.options.char == I8 and v > 127:
                v -= 256
            return self.number(v, I16)
        if node.type in ("double", "float"):
            return E(node.value, F64)
        text = node.value.lower()
        long = "l" in text
        text = text.rstrip("ul")
        if text.startswith("0") and len(text) > 1:
            v = int(text, 16) if text.startswith("0x") else int(text, 8)
            if not long and v <= 0xFFFF:
                return self.number(self.wrap(v, I16), I16)
        else:
            v = int(text)
            if not long and v <= 0x7FFF:
                return self.number(v, I16)
        return self.number(self.wrap(v, I32), I32)

    def string(self, text):
        data = []
        for part in re.findall(r'"((?:\\.|[^"\\])*)"', text):
            data += unescape(part)
        data.append(0)
        key = tuple(data)
        # -cs keeps one copy of equal texts in a file
        if not self.options.near or key not in self.strings:
            name = "t_%s_%d" % (self.name, len(self.strings) + 1)
            if not self.options.near:
                key = (len(self.strings),) + key
            self.strings[key] = (name, data)
        name = self.strings[key][0]
        return E(name, ("arr", self.options.char, len(data)))

    def x_ID(self, node):
        found = self.lookup(node.name)
        if found is None:
            # Calling an undeclared function declares it as int
            code = link_name(node.name)
            self.globals[node.name] = (code, ("func", I16))
            found = self.globals[node.name]
        return E(found[0], found[1])

    def x_ExprList(self, node):
        parts = [self.rvalue(n) for n in node.exprs]
        code = "(%s)" % ", ".join(p.code for p in parts)
        return E(code, parts[-1].type, True, any(p.call for p in parts))

    def x_Cast(self, node):
        t = self.type_of(node.to_type)
        e = self.rvalue(node.expr)
        if t == VOID:
            return E("(void)(%s)" % e.code, VOID, e.effect, e.call)
        return self.cast(e, t)

    def x_ArrayRef(self, node):
        p = self.rvalue(node.name)
        i = self.expr(node.subscript)
        self.overlap(node, node.name, node.subscript)
        return self.deref(self.add(p, i, 1, node))

    def x_StructRef(self, node):
        if node.type == "->":
            base = self.deref(self.rvalue(node.name))
        else:
            base = self.expr(node.name)
        t = self.structs[base.type[1]][1][node.field.name]
        return E("%s.m_%s" % (base.code, node.field.name), t, base.effect, base.call)

    def x_TernaryOp(self, node):
        c = self.rvalue(node.cond)
        a = self.rvalue(node.iftrue)
        b = self.rvalue(node.iffalse)
        if is_ptr(a.type):
            t = a.type
        elif is_ptr(b.type):
            t = b.type
        else:
            t = self.common(a.type, b.type)
        code = "(%s ? %s : %s)" % (c.code, self.cast(a, t).code, self.cast(b, t).code)
        return E(
            code, t, c.effect or a.effect or b.effect, c.call or a.call or b.call
        )

    def x_UnaryOp(self, node):
        op = node.op
        if op == "sizeof":
            if isinstance(node.expr, c_ast.Typename):
                return self.number(self.size(self.type_of(node.expr)), I16)
            return self.number(self.size(self.expr(node.expr).type), I16)
        if op == "&":
            e = self.expr(node.expr)
            if e.type[0] == "func":
                return self.decay(e)
            t = e.type
            return E("AD(%s)" % e.code, ptr(t), e.effect, e.call)
        if op == "*":
            return self.deref(self.rvalue(node.expr))
        if op in ("++", "--", "p++", "p--"):
            return self.step(node)
        e = self.rvalue(node.expr)
        if op == "!":
            if e.value is not None:
                return self.number(int(not e.value), I16)
            return E("(i16)!(%s)" % e.code, I16, e.effect, e.call)
        t = self.promote(e.type)
        if op == "+":
            return self.cast(e, t)
        if e.value is not None:
            v = -e.value if op == "-" else ~e.value
            return self.number(self.wrap(v, t), t)
        return E("(%s)%s(%s)" % (t[0], op, e.code), t, e.effect, e.call)

    def step(self, node):
        lv = self.expr(node.expr)
        t = lv.type
        sign = 1 if "+" in node.op else -1
        target = "(*v_)"
        if is_ptr(t):
            value = self.add(E(target, t), self.number(1, I16), sign, node).code
        else:
            value = "(%s)(%s %s 1)" % (t[0], target, "+" if sign > 0 else "-")
        head = "({ %s *v_ = &%s; " % (self.ctype(t), lv.code)
        if node.op.startswith("p"):
            code = head + "%s o_ = %s; %s = %s; o_; })" % (
                self.ctype(t), target, target, value,
            )  # fmt: skip
        else:
            code = head + "%s = %s; })" % (target, value)
        return E(code, t, True, lv.call)

    def binary(self, node, op, a, b):
        effect = a.effect or b.effect
        call = a.call or b.call
        if op in ("&&", "||"):
            return E("(i16)(%s %s %s)" % (a.code, op, b.code), I16, effect, call)
        if is_ptr(a.type) or is_ptr(b.type):
            return self.pointer_op(node, op, a, b, effect, call)
        if op in ("<<", ">>"):
            t = self.promote(a.type)
            if self.promote(b.type) not in (I16, U16):
                self.note(node, "shift by a long")
            if a.value is not None and b.value is not None:
                v = a.value << b.value if op == "<<" else a.value >> b.value
                return self.number(self.wrap(v, t), t)
            name = "SHL" if op == "<<" else "SHR"
            code = "%s_%s(%s, (u16)(%s))" % (name, t[0], a.code, b.code)
            return E(code, t, effect, call)
        t = self.common(a.type, b.type)
        if op in ("==", "!=", "<", ">", "<=", ">="):
            code = "(i16)(%s %s %s)" % (self.cast(a, t).code, op, self.cast(b, t).code)
            return E(code, I16, effect, call)
        a = self.cast(a, t)
        b = self.cast(b, t)
        if a.value is not None and b.value is not None and op not in "/%":
            v = {
                "+": a.value + b.value,
                "-": a.value - b.value,
                "*": a.value * b.value,
                "&": a.value & b.value,
                "|": a.value | b.value,
                "^": a.value ^ b.value,
            }[op]
            return self.number(self.wrap(v, t), t)
        if op in "/%" and t != F64:
            if b.value is not None and b.value != 0:
                code = "(%s)(%s %s %s)" % (t[0], a.code, op, b.code)
            else:
                name = "DIV" if op == "/" else "MOD"
                code = "%s_%s(%s, %s)" % (name, t[0], a.code, b.code)
        else:
            code = "(%s)(%s %s %s)" % (t[0], a.code, op, b.code)
        return E(code, t, effect, call)

    def pointer_op(self, node, op, a, b, effect, call):
        near = self.options.near
        if op in ("==", "!="):
            for e in (a, b):
                if not is_ptr(e.type) and e.value != 0:
                    self.note(node, "pointer compared with a number")
            return E("(i16)(%s %s %s)" % (a.code, op, b.code), I16, effect, call)
        if op in ("<", ">", "<=", ">="):
            macro = "LOW" if near else ""
            code = "(i16)(%s(%s) %s %s(%s))" % (macro, a.code, op, macro, b.code)
            return E(code, I16, effect, call)
        if op == "+":
            if is_ptr(b.type):
                a, b = b, a
            r = self.add(a, b, 1, node)
        elif op == "-" and is_ptr(b.type):
            size = self.size(a.type[1])
            t = I16 if near else I32
            macro = "LOW" if near else ""
            code = "((i32)%s(%s) - (i32)%s(%s))" % (macro, a.code, macro, b.code)
            return E("(%s)(%s / %d)" % (t[0], code, size), t, effect, call)
        elif op == "-":
            r = self.add(a, b, -1, node)
        else:
            raise TranslateError("pointer %s at %s" % (op, node.coord))
        r.effect = effect
        r.call = call
        return r

    def x_BinaryOp(self, node):
        a = self.rvalue(node.left)
        b = self.rvalue(node.right)
        if node.op in ("&&", "||"):
            return self.binary(node, node.op, a, b)
        self.overlap(node, node.left, node.right)
        # Calls come first, then the left side. The compiler has to be told
        if b.call or b.effect:
            t = a.type
            name = "a%d_" % self.unique()
            second = "b%d_" % self.unique()
            if a.call or not b.call:
                order = (a, name), (b, second)
            else:
                order = (b, second), (a, name)
            head = "".join(
                "%s %s = %s; " % (self.ctype(e.type), n, e.code) for e, n in order
            )
            r = self.binary(node, node.op, E(name, t), E(second, b.type, value=b.value))
            return E("({ %s%s; })" % (head, r.code), r.type, True, a.call or b.call)
        return self.binary(node, node.op, a, b)

    def unique(self):
        self.counter += 1
        return self.counter

    def x_Assignment(self, node):
        lv = self.expr(node.lvalue)
        rv = self.rvalue(node.rvalue)
        self.overlap(node, node.lvalue, node.rvalue)
        t = lv.type
        effect = lv.call or rv.call
        if node.op == "=":
            if t[0] == "struct":
                return E("(%s = %s)" % (lv.code, rv.code), t, True, effect)
            if is_ptr(t) and not is_ptr(rv.type) and rv.value != 0:
                self.note(node, "number stored in a pointer")
            if is_ptr(rv.type) and not is_ptr(t):
                self.note(node, "pointer stored in a number")
            value = self.cast(rv, t)
            if not (lv.effect or lv.call) or not (rv.effect or rv.call):
                if rv.effect or rv.call:
                    v = "r%d_" % self.unique()
                    code = "({ %s %s = %s; %s = %s; })" % (
                        self.ctype(t), v, value.code, lv.code, v,
                    )  # fmt: skip
                else:
                    code = "(%s = %s)" % (lv.code, value.code)
                return E(code, t, True, effect)
            v = "l%d_" % self.unique()
            r = "r%d_" % self.unique()
            c = self.ctype(t)
            left = "%s *%s = &%s; " % (c, v, lv.code)
            right = "%s %s = %s; " % (c, r, value.code)
            head = left + right if rv.call else right + left
            return E("({ %s*%s = %s; })" % (head, v, r), t, True, effect)
        op = node.op[:-1]
        c = self.ctype(t)
        v = "l%d_" % self.unique()
        r = "r%d_" % self.unique()
        right = "%s %s = %s; " % (self.ctype(rv.type), r, rv.code)
        left = "%s *%s = &%s; " % (c, v, lv.code)
        head = left + right if lv.effect and rv.call else right + left
        if is_ptr(t):
            value = self.add(
                E("*" + v, t), E(r, rv.type), 1 if op == "+" else -1, node
            )
        else:
            value = self.binary(
                node, op, E("*" + v, t), E(r, rv.type, value=rv.value)
            )
            value = self.cast(value, t)
        return E("({ %s*%s = %s; })" % (head, v, value.code), t, True, effect)

    # Order of evaluation

    def changed(self, node):
        """Variables an expression changes with ++, -- or an assignment."""
        found = set()

        class Visit(c_ast.NodeVisitor):
            def visit_UnaryOp(self, n):
                if n.op in ("++", "--", "p++", "p--") and isinstance(n.expr, c_ast.ID):
                    found.add(n.expr.name)
                self.generic_visit(n)

            def visit_Assignment(self, n):
                if isinstance(n.lvalue, c_ast.ID):
                    found.add(n.lvalue.name)
                self.generic_visit(n)

        Visit().visit(node)
        return found

    def used(self, node):
        found = set()

        class Visit(c_ast.NodeVisitor):
            def visit_ID(self, n):
                found.add(n.name)

        Visit().visit(node)
        return found

    def overlap(self, node, left, right):
        hit = (self.changed(left) & self.used(right)) | (
            self.changed(right) & self.used(left)
        )
        if hit:
            self.note(node, "order matters for %s" % ", ".join(sorted(hit)))

    # Calls

    def x_FuncCall(self, node):
        args = [self.rvalue(a) for a in node.args.exprs] if node.args else []
        if node.args:
            for i, a in enumerate(node.args.exprs):
                for b in node.args.exprs[i + 1 :]:
                    self.overlap(node, a, b)
        args = [self.cast(a, self.promote(a.type)) for a in args]
        head = ""
        busy = [a for a in args if a.call or a.effect]
        if busy and len(args) > 1:
            named = {}
            for a in sorted(args, key=lambda a: not a.call):
                if a.value is not None:
                    continue
                n = "c%d_" % self.unique()
                head += "%s %s = %s; " % (self.ctype(a.type), n, a.code)
                named[id(a)] = E(n, a.type)
            args = [named.get(id(a), a) for a in args]
        fn = self.expr(node.name)
        if fn.type[0] != "func":
            raise TranslateError("call of %s at %s" % (fn.type, node.coord))
        result = fn.type[1]
        if isinstance(node.name, c_ast.ID):
            real = self.program.signature(self, node.name.name)
            if real is None:
                raise TranslateError("no function %s" % node.name.name)
            code, returned, params, varargs = real
            self.protos[code] = (returned, params, varargs)
            call = "%s(%s)" % (code, self.arguments(node, args, params, varargs))
        else:
            # Handlers from a table
            returned = result
            types = ", ".join(self.ctype(a.type) for a in args) or "void"
            call = "((%s (*)(%s))A(%s))(%s)" % (
                self.ctype(result), types, fn.code, ", ".join(a.code for a in args),
            )  # fmt: skip
        if returned != result and self.valued:
            if returned == VOID:
                self.note(node, "value of a function that returns none")
                call = "({ %s; (%s)0; })" % (call, self.ctype(result))
            elif is_ptr(returned) != is_ptr(result) or (
                returned not in SMALL and self.size(returned) < self.size(result)
            ):
                self.note(node, "returns %s, used as %s" % (returned, result))
            if returned != VOID and returned != result:
                call = "(%s)%s" % (self.ctype(result), call)
        if head:
            call = "({ %s%s; })" % (head, call)
        return E(call, result, True, True)

    def words(self, args):
        out = []
        for a in args:
            n = self.size(a.type) // 2
            for i in range(n):
                shift = " >> %d" % (16 * i) if i else ""
                out.append("(u16)((u32)(%s)%s)" % (a.code, shift))
        return "(const u16[]){%s}" % ", ".join(out + ["0", "0"])

    def arguments(self, node, args, params, varargs):
        fixed = args[: len(params)]
        same = len(args) >= len(params) and all(
            self.size(a.type) == self.size(self.promote(p))
            for a, p in zip(fixed, params)
        )
        if same:
            out = [self.cast(a, p).code for a, p in zip(fixed, params)]
            if varargs:
                out.append(self.words(args[len(params) :]))
            elif len(args) > len(params):
                self.note(node, "%d arguments too many" % (len(args) - len(params)))
            return ", ".join(out)
        self.note(
            node,
            "arguments %s for parameters %s"
            % ([a.type[0] for a in args], [p[0] for p in params]),
        )
        if varargs:
            raise TranslateError("varargs mismatch at %s" % node.coord)
        out = []
        at = 0
        total = sum(self.size(a.type) // 2 for a in args)
        words = self.words(args)
        for p in params:
            n = self.size(self.promote(p)) // 2
            if at + n > total:
                out.append("0")
            elif n == 1:
                out.append("(%s)%s[%d]" % (self.ctype(p), words, at))
            else:
                out.append("LONGAT(%s, %d)" % (words, at))
            at += n
        return ", ".join(out)

    # Statements

    def emit(self, text):
        self.body.append(text)

    def condition(self, node):
        self.valued = True
        return self.rvalue(node).code

    def statement(self, node):
        if node is None:
            self.emit(";")
            return
        kind = type(node).__name__
        method = getattr(self, "s_" + kind, None)
        if method is None:
            self.valued = isinstance(node, c_ast.Assignment)
            e = self.expr_statement(node)
            self.emit("%s;" % e)
            return
        method(node)

    def expr_statement(self, node):
        if isinstance(node, c_ast.FuncCall):
            # Arguments still need their values
            self.valued = True
            before = len(self.program.notes)
            e = self.expr(node).code
            keep = self.program.notes[before:]
            drop = ("value of a function", "returns")
            self.program.notes[before:] = [
                n for n in keep if not n.split(" ", 1)[1].startswith(drop)
            ]
            return e
        self.valued = True
        return self.expr(node).code

    def s_Compound(self, node):
        self.emit("{")
        self.scopes.append({})
        for n in node.block_items or []:
            self.statement(n)
        self.scopes.pop()
        self.emit("}")

    def s_Decl(self, node):
        t = self.type_of(node.type)
        if node.name is None:
            return
        if t[0] == "func" or "extern" in node.storage:
            self.scopes[-1][node.name] = (link_name(node.name), t)
            if t[0] != "func":
                self.data[link_name(node.name)] = t
            return
        if "static" in node.storage:
            raise TranslateError("static local at %s" % node.coord)
        name = "l_" + node.name
        self.scopes[-1][node.name] = (name, t)
        self.emit("%s;" % self.declare(t, name))
        if node.init is not None:
            self.valued = True
            v = self.cast(self.rvalue(node.init), t)
            self.emit("%s = %s;" % (name, v.code))

    def s_DeclList(self, node):
        for d in node.decls:
            self.s_Decl(d)

    def s_EmptyStatement(self, node):
        self.emit(";")

    def s_If(self, node):
        self.emit("if (%s) {" % self.condition(node.cond))
        self.statement(node.iftrue)
        self.emit("}")
        if node.iffalse is not None:
            self.emit("else {")
            self.statement(node.iffalse)
            self.emit("}")

    def s_While(self, node):
        self.emit("while (%s) {" % self.condition(node.cond))
        self.statement(node.stmt)
        self.emit("}")

    def s_DoWhile(self, node):
        self.emit("do {")
        self.statement(node.stmt)
        self.emit("} while (%s);" % self.condition(node.cond))

    def s_For(self, node):
        parts = []
        for part in (node.init, node.cond, node.next):
            parts.append("" if part is None else self.condition(part))
        self.emit("for (%s; %s; %s) {" % tuple(parts))
        self.statement(node.stmt)
        self.emit("}")

    def s_Switch(self, node):
        self.valued = True
        e = self.rvalue(node.cond)
        self.switch_type = self.promote(e.type)
        self.emit("switch (%s) {" % self.cast(e, self.switch_type).code)
        self.statement(node.stmt)
        self.emit("}")

    def s_Case(self, node):
        e = self.cast(self.expr(node.expr), self.switch_type)
        self.emit("case %s:;" % e.code)
        for n in node.stmts or []:
            self.statement(n)

    def s_Default(self, node):
        self.emit("default:;")
        for n in node.stmts or []:
            self.statement(n)

    def s_Break(self, node):
        self.emit("break;")

    def s_Continue(self, node):
        self.emit("continue;")

    def s_Goto(self, node):
        self.emit("goto L_%s;" % node.name)

    def s_Label(self, node):
        self.emit("L_%s:;" % node.name)
        self.statement(node.stmt)

    def s_Return(self, node):
        t = self.returned
        if node.expr is None:
            self.emit("return;" if t == VOID else "return 0;")
            return
        self.valued = True
        e = self.rvalue(node.expr)
        if t == VOID:
            self.emit("%s;" % e.code)
            self.emit("return;")
            return
        self.emit("return %s;" % self.cast(e, t).code)

    # Top level

    def params(self, node):
        """Parameter names and types of a function definition."""
        decl = node.decl.type
        names = []
        types = {}
        for p in decl.args.params if decl.args else []:
            names.append(p.name)
            if isinstance(p, c_ast.Decl):
                types[p.name] = self.type_of(p.type)
        for d in node.param_decls or []:
            types[d.name] = self.type_of(d.type)
        out = []
        for n in names:
            t = types.get(n, I16)
            if t[0] == "arr":
                t = ptr(t[1])
            out.append((n, t))
        return out

    def collect(self):
        """Read the declarations, so that calls know what they call."""
        for node in self.tree.ext:
            if isinstance(node, c_ast.FuncDef):
                params = self.params(node)
                static = "static" in node.decl.storage
                name = node.decl.name
                code = "%s_%s" % (self.name, name) if static else link_name(name)
                returned = self.type_of(node.decl.type.type)
                self.globals[name] = (code, ("func", returned))
                self.program.define(code, returned, [t for _, t in params], static)
            elif isinstance(node, c_ast.Typedef):
                self.typedefs[node.name] = self.type_of(node.type)
            elif isinstance(node, c_ast.Decl):
                t = self.type_of(node.type)
                if node.name is None:
                    continue
                static = "static" in node.storage
                name = node.name
                code = "%s_%s" % (self.name, name) if static else link_name(name)
                if t[0] == "arr" and t[2] is None and node.init is not None:
                    t = ("arr", t[1], self.count(node.init))
                if name not in self.globals or "extern" not in node.storage:
                    self.globals[name] = (code, t)

    def count(self, init):
        if isinstance(init, c_ast.InitList):
            return len(init.exprs)
        return len(self.string(init.value).code and unescape(init.value[1:-1])) + 1

    def translate(self):
        definitions = []
        code = []
        for node in self.tree.ext:
            if isinstance(node, c_ast.FuncDef):
                code += self.define_function(node)
            elif isinstance(node, c_ast.Decl) and node.name is not None:
                name, t = self.globals[node.name]
                if t[0] == "func":
                    continue
                if "extern" in node.storage and node.init is None:
                    self.data[name] = t
                    continue
                definitions.append((name, t, node))
        lines = ["// Made by port/translate.py from %s" % self.path.replace("\\", "/")]
        lines += ["// Changes belong in that file", "", '#include "lattice.h"', ""]
        lines += self.out + [""]
        own = {name for name, _, _ in definitions}
        self.defined = own
        for name, t in self.data.items():
            if name not in own and name not in self.program.runtime.data:
                lines.append("extern %s;" % self.declare(t, name))
        for name, (returned, params, varargs) in self.program.functions.items():
            lines.append(self.prototype(name, returned, params, varargs) + ";")
        data = []
        starts = []
        for name, t, node in definitions:
            init = None
            if node.init is not None:
                init = self.initial(node.init, t, name)
            if name not in self.program.layout:
                data.append("DATA %s%s;" % (self.declare(t, name), " = " + init if init else ""))
                continue
            data.append("extern %s;" % self.declare(t, name))
            if init:
                first = "first" + name[1:]
                data.append("static const %s = %s;" % (self.declare(t, first), init))
                starts.append("    memcpy(&%s, &%s, sizeof %s);" % (name, first, first))
        for name, bytes_ in self.strings.values():
            lines.append("DATA %s %s[] = {%s};" % (
                self.options.char[0], name,
                ", ".join(str(self.wrap(b, self.options.char)) for b in bytes_),
            ))  # fmt: skip
        lines += data
        lines += code
        lines += ["", "void setup_%s(void)" % self.name, "{"]
        lines += starts + self.setup
        lines += ["}", ""]
        return indent(lines)

    def prototype(self, name, returned, params, varargs=False):
        parts = [self.ctype(p) for p in params]
        if varargs:
            parts.append("const u16 *")
        return "%s %s(%s)" % (self.ctype(returned), name, ", ".join(parts) or "void")

    def define_function(self, node):
        self.body = []
        params = self.params(node)
        name = node.decl.name
        code, t = self.globals[name]
        self.returned = t[1]
        self.function = name
        self.scopes = [{n: ("l_" + n, p) for n, p in params}]
        head = ", ".join(self.declare(p, "l_" + n) for n, p in params) or "void"
        self.emit("")
        static = "static " if "static" in node.decl.storage else ""
        self.emit("%s%s %s(%s)" % (static, self.ctype(self.returned), code, head))
        self.emit("{")
        self.scopes.append({})
        for n in node.body.block_items or []:
            self.statement(n)
        if name in LEFTOVERS:
            self.emit("return %s;" % self.globals[LEFTOVERS[name]][0])
        elif self.returned != VOID:
            self.emit("return 0;")
        self.emit("}")
        self.scopes = []
        return self.body

    def initial(self, init, t, path):
        """C initializer of a global. Pointers are set by setup_NAME."""
        self.valued = True
        if t[0] == "arr":
            if isinstance(init, c_ast.Constant) and init.type == "string":
                data = unescape(init.value[1:-1]) + [0]
                return "{%s}" % ", ".join(str(self.wrap(b, t[1])) for b in data[: t[2]])
            parts = [
                self.initial(x, t[1], "%s[%d]" % (path, i))
                for i, x in enumerate(init.exprs)
            ]
            return "{%s}" % ", ".join(parts)
        if t[0] == "struct":
            members = list(self.structs[t[1]][1].items())
            parts = [
                self.initial(x, m, "%s.m_%s" % (path, n))
                for x, (n, m) in zip(init.exprs, members)
            ]
            return "{%s}" % ", ".join(parts)
        e = self.cast(self.rvalue(init), t)
        if e.value is not None:
            return str(e.value)
        self.setup.append("    %s = %s;" % (path, e.code))
        return "0"


class Program:
    """One of the three programs."""

    def __init__(self, name, sources):
        self.options = Options(name)
        self.runtime = Runtime()
        self.layout = read_layout(name)
        self.functions = {}
        self.notes = []
        self.modules = [Module(self, p, parse(p, self.options)) for p in sources]
        for m in self.modules:
            m.collect()

    def define(self, code, returned, params, static):
        if code in self.functions:
            raise TranslateError("%s is defined twice" % code)
        self.functions[code] = (returned, params, False)

    def signature(self, module, name):
        code = module.lookup(name)[0]
        for table in (self.functions, self.runtime.functions):
            if code in table:
                returned, params, varargs = table[code]
                return code, returned, params, varargs
        return None

    def block_limit(self):
        """How many memory blocks fit in the table of dosio.c, 0 without a table."""
        table = self.layout.get("x_blocks")
        if table is None:
            return 0
        return (min(at for at in self.layout.values() if at > table) - table) // 4

    def write(self, folder):
        os.makedirs(folder, exist_ok=True)
        files = []
        for m in self.modules:
            path = os.path.join(folder, m.name + ".c")
            save(path, m.translate())
            files.append(path)
        path = os.path.join(folder, "init.c")
        names = [m.name for m in self.modules]
        heads = "".join("void setup_%s(void);\n" % n for n in names)
        calls = "".join("    setup_%s();\n" % n for n in names)
        limit = "const unsigned short block_limit = %d;\n" % self.block_limit()
        save(path, "%s%s\nvoid init_modules(void)\n{\n%s}\n" % (heads, limit, calls))
        files.append(path)
        files.append(self.write_start(folder))
        return files

    def write_start(self, folder):
        """main has two or three parameters, depending on the program."""
        count = len(self.functions["x_main"][1])
        path = os.path.join(folder, "start.c")
        text = '#include "lattice.h"\n\n'
        text += "i16 x_main(%s);\n\n" % ", ".join(["i16", "ptr", "ptr"][:count])
        text += "void run_main(i16 argc, ptr argv)\n{\n"
        text += "    x_main(%s);\n}\n" % ", ".join(["argc", "argv", "0"][:count])
        save(path, text)
        return path


# All globals go in .dgroup, one 64 KB block like the data segment on DOS
SCRIPT = """/* Made by port/translate.py */

INPUT(%s)

SECTIONS
{
    /* Windows wants no gaps between sections, so the block starts with padding */
    .dgroup __image_base__ + 0x1000 : { . = 0xF000 + 0x%04X; *(.dgroup) }
    .text ALIGN(0x1000) : { *(.text .text.*) }
    .rdata ALIGN(0x1000) : { *(.rdata .rdata.*) }
    .data ALIGN(0x1000) : { *(.data .data.*) }
    .bss ALIGN(0x1000) : { *(.bss .bss.*) *(COMMON) }
    .idata ALIGN(0x1000) :
    {
        KEEP(SORT(*)(.idata$2))
        KEEP(SORT(*)(.idata$3))
        LONG(0); LONG(0); LONG(0); LONG(0); LONG(0);
        KEEP(SORT(*)(.idata$4))
        __IAT_start__ = .;
        KEEP(SORT(*)(.idata$5))
        __IAT_end__ = .;
        KEEP(SORT(*)(.idata$6))
        KEEP(SORT(*)(.idata$7))
    }
    /DISCARD/ : { *(.comment) *(.eh_frame) *(.debug*) *(.note*) }
    ASSERT(SIZEOF(.dgroup) <= 0x1F000, "the globals don't fit in 64 KB")
}
"""


def linker_script(program, files):
    """The variables start at 0x410000, each at the offset it has on DOS."""
    layout = dict(program.layout)
    objects = [os.path.splitext(os.path.basename(f))[0] + ".o" for f in files]
    script = SCRIPT % (" ".join(objects + ["runtime.o", "console.o"]), layout.pop("(stack)"))
    for symbol, offset in layout.items():
        if symbol not in program.runtime.data:
            # 32-bit programs have an underscore in front of every name
            script += "%s = 0x%X;\n" % (symbol, 0x410000 + offset)
            script += "_%s = 0x%X;\n" % (symbol, 0x410000 + offset)
    return script


def sources(name):
    files = sorted(glob.glob(os.path.join(ROOT, "src", name, "*.c")))
    if name != "lib":
        files.append(os.path.join(ROOT, "src", "common", "dosio.c"))
    return [os.path.relpath(f, ROOT).replace("\\", "/") for f in files]


def translate(name):
    program = Program(name, sources(name))
    folder = os.path.join("port", "code", name)
    files = program.write(folder)
    save(os.path.join(folder, "link.ld"), linker_script(program, files))
    return folder, program.notes


def main():
    names = [n.lower() for n in sys.argv[1:] if n != "-v"] or list(NAMES)
    os.chdir(ROOT)
    with ProcessPoolExecutor(len(names)) as pool:
        for folder, notes in pool.map(translate, names):
            print(folder)
            if "-v" in sys.argv:
                print("".join("    %s\n" % n for n in notes), end="")


if __name__ == "__main__":
    try:
        main()
    except TranslateError as error:
        sys.exit(str(error))
