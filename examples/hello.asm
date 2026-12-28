* Adds up a few numbers
*
*     m68k -q hello -d
*     l68k -q -c hello -l1000 -ohello -x

COUNT:  equ     5

; Clears a data register
clear:  macro   reg
        moveq   #0,reg
        endm

        CODE

start:  lea     table,a0
        moveq   #COUNT-1,d1
        clear   d0
?loop:  add.w   (a0)+,d0        ; ? makes the label local
        dbra    d1,?loop
        lea     total,a0
        move.w  d0,(a0)
        rts

table:  dc.w    1,2,3,4,5
total:  dc.w    0

        end     start
