// What the translated code needs
// Sizes and pointers work as in Lattice C 3.10 for DOS, see translate.py

#ifndef LATTICE_H
#define LATTICE_H

typedef signed char i8;
typedef unsigned char u8;
typedef short i16 __attribute__((aligned(1)));
typedef unsigned short u16 __attribute__((aligned(1)));
typedef int i32 __attribute__((aligned(1)));
typedef unsigned int u32 __attribute__((aligned(1)));
typedef unsigned long long u64 __attribute__((aligned(1)));
typedef float f32 __attribute__((aligned(1)));
typedef double f64 __attribute__((aligned(1)));

// Pointers are 32 bits in every build, the 64-bit one stays below 4 GB
typedef u32 ptr;

void *memcpy(void *to, const void *from, __SIZE_TYPE__ size);

// All globals share one 64 KB block, like the data segment on DOS
#define DATA __attribute__((section(".dgroup"), used))

// DOS programs can read address 0 without crashing, and these do on some errors
// So the first 64 KB of addresses go to a spare block
extern u8 low_memory[0x10000];

static inline void *A(u32 p)
{
    if (p < 0x10000) {
        return low_memory + p;
    }
    return (void *)(__UINTPTR_TYPE__)p;
}

// clang-format off
#define AD(x) ((ptr)(__UINTPTR_TYPE__)&(x))
#define FN(x) ((ptr)(__UINTPTR_TYPE__)&(x))
// clang-format on

// Only the low 16 bits of a near pointer move
#define LOW(p) ((u16)(p))
#define FAR(p, n) ((ptr)((p) + (n)))

static inline ptr NEAR(ptr p, i32 n)
{
    return (p & 0xFFFF0000u) | (u16)(p + n);
}

static inline u32 LONGAT(const u16 *words, int at)
{
    return words[at] | ((u32)words[at + 1] << 16);
}

void divide_error(void);

#define SHIFTS(type, bits)                                                                         \
    static inline type SHL_##type(type v, u16 n)                                                   \
    {                                                                                              \
        return n < bits ? (type)((u32)v << n) : 0;                                                 \
    }                                                                                              \
    static inline type SHR_##type(type v, u16 n)                                                   \
    {                                                                                              \
        return n < bits ? (type)(v >> n) : (type)(v < 0 ? -1 : 0);                                 \
    }

#define DIVIDES(type)                                                                              \
    static inline type DIV_##type(type a, type b)                                                  \
    {                                                                                              \
        if (b == 0) {                                                                              \
            divide_error();                                                                        \
        }                                                                                          \
        return b == (type) - 1 && (type) - 1 < 0 ? (type)(0 - (u32)a) : (type)(a / b);             \
    }                                                                                              \
    static inline type MOD_##type(type a, type b)                                                  \
    {                                                                                              \
        if (b == 0) {                                                                              \
            divide_error();                                                                        \
        }                                                                                          \
        return b == (type) - 1 && (type) - 1 < 0 ? 0 : (type)(a % b);                              \
    }

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wtype-limits"
SHIFTS(i16, 16)
SHIFTS(u16, 16)
SHIFTS(i32, 32)
SHIFTS(u32, 32)
DIVIDES(i16)
DIVIDES(u16)
DIVIDES(i32)
DIVIDES(u32)
#pragma GCC diagnostic pop

#include "runtime.h"

#endif
