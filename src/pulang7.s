@ Sisi ARM7 untuk kembali ke menu. Disalin ke VRAM C (0x06000000), tidak bergantung alamat.
@ Urutan lewat IPC_SYNC: ARM7 1 = biner ARM7 tersalin, ARM9 2 = biner ARM9 siap, ARM7 3, ARM9 0, ARM7 0.
    .syntax unified
    .arch armv4t
    .arm
    .section .rodata
    .align 2
    .global pulang7, pulang7_prm, pulang7_end
pulang7:
    mov     r8, #0x04000000
    mov     r0, #0
    str     r0, [r8, #0x208]            @ IME
    str     r0, [r8, #0x210]            @ IE
    mvn     r1, #0
    str     r1, [r8, #0x214]            @ IF
    add     r1, r8, #0x400              @ 16 kanal suara
    mov     r2, #64
1:  str     r0, [r1], #4
    subs    r2, r2, #1
    bne     1b
    add     r1, r8, #0xB0               @ DMA
    mov     r2, #12
2:  str     r0, [r1], #4
    subs    r2, r2, #1
    bne     2b
    add     r1, r8, #0x100              @ pewaktu
    str     r0, [r1]
    str     r0, [r1, #4]
    str     r0, [r1, #8]
    str     r0, [r1, #12]
    add     r1, r8, #0x180
    mov     r2, #0x4000                 @ kosongkan antrean, hapus galat
    orr     r2, r2, #8
    strh    r2, [r1, #4]
    adr     r3, pulang7_prm
    ldmia   r3, {r4, r5, r6, r7}        @ asal, tujuan, ukuran, mulai
    adds    r6, r6, #3
    bics    r6, r6, #3
    beq     4f
3:  ldr     r0, [r4], #4
    str     r0, [r5], #4
    subs    r6, r6, #4
    bne     3b
4:  mov     r0, #0x100
    strh    r0, [r1]                    @ 1
5:  ldrh    r0, [r1]
    and     r0, r0, #15
    cmp     r0, #2
    bne     5b
    mov     r0, #0x300
    strh    r0, [r1]                    @ 3
6:  ldrh    r0, [r1]
    ands    r0, r0, #15
    bne     6b
    strh    r0, [r1, #4]
    strh    r0, [r1]                    @ 0
    bx      r7
    .align 2
pulang7_prm:
    .word   0, 0, 0, 0
pulang7_end:
