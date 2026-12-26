// SPDX-License-Identifier: MIT
    .text
    .option push
    .option arch, +zicsr
    .macro MEASURE name, late
    .globl \name
    .type \name, @function
\name:
    addi sp, sp, -16
    sw   ra, 12(sp)
    sw   s0, 8(sp)
    li   s0, 0x7fd
    csrw mcountinhibit, zero
    jal  ra, t3_work
    .if \late
    nop
    .endif
    csrw mcountinhibit, s0
    .if !\late
    nop
    .endif
    lw   s0, 8(sp)
    lw   ra, 12(sp)
    addi sp, sp, 16
    ret
    .size \name, .-\name
    .endm
    MEASURE t3_measure_early, 0
    MEASURE t3_measure_late, 1
    .option pop
