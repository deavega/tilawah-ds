@ Sisi ARM9 untuk kembali ke menu. Berjalan dari ITCM supaya RAM utama boleh ditimpa.
@ r0 = {asal, tujuan, ukuran, mulai, kepala 0x170, argv 7 kata, akhir pembersihan}
    .syntax unified
    .arch armv5te
    .cpu arm946e-s
    .arm
    .section .itcm.text.pulang9, "ax", %progbits
    .align 2
    .global pulang9
    .type pulang9, %function
pulang9:
    ldmia   r0, {r4-r10}                @ r4 asal, r5 tujuan, r6 ukuran, r7 mulai, r8 kepala, r9 argv, r10 akhir
    mov     r11, #0x04000000
    add     r12, r11, #0x180
1:  ldrh    r0, [r12]                   @ tunggu ARM7 selesai menyalin
    and     r0, r0, #15
    cmp     r0, #1
    bne     1b
    mov     r0, #0                      @ kepala dan argv, lewat cermin tanpa singgahan
    ldr     r1, =0x027FFE00
    mov     r2, #0x170
2:  ldr     r3, [r8], #4
    str     r3, [r1], #4
    subs    r2, r2, #4
    bne     2b
    ldr     r1, =0x027FFE70
    mov     r2, #7
3:  ldr     r3, [r9], #4
    str     r3, [r1], #4
    subs    r2, r2, #1
    bne     3b
4:  ldr     r3, [r4], #4                @ maju: tujuan selalu di bawah asal
    str     r3, [r5], #4
    subs    r6, r6, #4
    bgt     4b
    mov     r0, #0
5:  cmp     r5, r10
    strlo   r0, [r5], #4
    blo     5b
    ldr     r1, =0x04000000             @ layar utama dan kedua
    str     r0, [r1]
    mov     r2, #0x08
6:  str     r0, [r1, r2]
    add     r2, r2, #4
    cmp     r2, #0x60
    blo     6b
    strh    r0, [r1, #0x6C]
    ldr     r1, =0x04001000
    mov     r2, #0
7:  str     r0, [r1, r2]
    add     r2, r2, #4
    cmp     r2, #0x60
    blo     7b
    strh    r0, [r1, #0x6C]
    add     r1, r11, #0xB0              @ DMA
    mov     r2, #12
8:  str     r0, [r1], #4
    subs    r2, r2, #1
    bne     8b
    add     r1, r11, #0x100             @ pewaktu
    str     r0, [r1]
    str     r0, [r1, #4]
    str     r0, [r1, #8]
    str     r0, [r1, #12]
    add     r1, r11, #0x240
    strb    r0, [r1, #0]
    strb    r0, [r1, #1]
    strb    r0, [r1, #3]
    strb    r0, [r1, #4]
    strb    r0, [r1, #5]
    strb    r0, [r1, #6]
    mov     r2, #3
    strb    r2, [r1, #7]                @ WRAM bersama untuk ARM7
    strb    r0, [r1, #8]
    strb    r0, [r1, #9]
    add     r1, r11, #0x300
    ldr     r2, =0x820F
    strh    r2, [r1, #4]
    add     r1, r11, #0x200
    ldr     r2, =0xE880                 @ kartu slot-1 untuk ARM7, seperti saat program baru dimulai
    strh    r2, [r1, #4]
    mvn     r2, #0
    str     r0, [r1, #0x10]             @ IE
    str     r2, [r1, #0x14]             @ IF
    mov     r2, #0x4000
    orr     r2, r2, #8
    strh    r2, [r12, #4]
    mov     r2, #0x200
    strh    r2, [r12]                   @ 2
9:  ldrh    r2, [r12]
    and     r2, r2, #15
    cmp     r2, #3
    bne     9b
    strh    r0, [r12, #4]
    strh    r0, [r12]                   @ 0
10: ldrh    r2, [r12]
    ands    r2, r2, #15
    bne     10b
    ldr     r1, =0x0300000A             @ DTCM 16 KB di 0x03000000, ITCM 32 MB dari 0
    mcr     p15, 0, r1, c9, c1, 0
    mov     r1, #0x20
    mcr     p15, 0, r1, c9, c1, 1
    ldr     r1, =0x00052078
    mcr     p15, 0, r1, c1, c0, 0
    ldr     r1, =0x03003F80
    msr     cpsr_c, #0xD3
    mov     sp, r1
    sub     r1, r1, #0x100
    msr     cpsr_c, #0xD2
    mov     sp, r1
    sub     r1, r1, #0x100
    msr     cpsr_c, #0xDF
    mov     sp, r1
    bx      r7
    .pool
    .size pulang9, . - pulang9
