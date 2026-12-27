.syntax unified
.cpu arm946e-s
.arm
.global start
start:
#ifdef THREE
 mov r0,#256
 bl alloc

#endif
#ifdef THREE
 blx convert
#else
 blx convert
 b resume
#endif
.thumb
.thumb_func
convert:
#ifdef THREE
 cmp r0,#0
 beq .
 push {r5,r6}
 mov r6,fp
 mov fp,r0
#else
 add r0,sp,#8
#endif
 movs r2,#0
 movs r3,#0
1:
 ldrb r1,[r6,r2]
 strb r1,[r0,r2]
 cmp r1,#47
 bne 3f
 adds r3,r2,#1
3:
 cmp r1,#0
 beq 2f
 adds r2,#1
 cmp r2,#250
 blo 1b
 b .
2:
 adds r6,r0,r2
 adds r6,#3
 adds r1,r0,#6
5:
 ldrb r5,[r0,r2]
 strb r5,[r1,r2]
 subs r2,#1
 cmp r2,r3
 bge 5b
 adds r1,r0,r3
 adr r2,strings
 movs r5,#6
6:
 subs r5,#1
 ldrb r3,[r2,r5]
 strb r3,[r1,r5]
 cmp r5,#3
 bhs 6b
 strb r3,[r6,r5]
 cmp r5,#0
 bne 6b
#ifdef THREE
 pop {r5,r6}
 movs r0,#128
 .inst.w 0xf003ec80
 movs r6,r0


 mov r2,sl
 adds r2,#172
 ldrb r3,[r2]
 ldrb r0,[r2,#1]
 str r0,[sp]
 ldrb r0,[r2,#2]
 str r0,[sp,#4]
 ldrb r0,[r2,#3]
 str r0,[sp,#8]
 ldrb r0,[r2,#16]
 str r0,[sp,#12]
 movs r0,r6
 movs r1,#128
 ldr r2,=0x0680e238
 .inst.w 0xf00ceb28
 movs r1,r6
 ldr r0,=0x0680f414
 .inst.w 0xf001ecdc
 .balign 4
 bx pc
 .balign 4
 .arm
 b resume2
 .thumb
#else
 cmp r4,r5
 bx lr
#endif
.balign 4
strings: .ascii "saves/"
