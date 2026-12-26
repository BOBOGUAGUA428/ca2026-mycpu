// SPDX-License-Identifier: MIT
    .text
    .globl experiment
    .type experiment, @function
experiment:
    addi sp, sp, -16
    sw s0, 12(sp)
    la t1, t4_hazard_value
    srli t1, t1, 1
    li t0, 32

    .globl t4_hazard_loop
t4_hazard_loop:
    addi t0, t0, -1
    .globl t4_hazard_add
t4_hazard_add:
    add a1, t1, t1
    .globl t4_hazard_load
t4_hazard_load:
    lw s0, 0(a1)
    .globl t4_hazard_branch
t4_hazard_branch:
    bnez t0, t4_hazard_loop
    .globl t4_hazard_done
t4_hazard_done:
    li t2, 0x12345678
    xor a0, s0, t2
    snez a0, a0
    lw s0, 12(sp)
    addi sp, sp, 16
    ret
    .size experiment, .-experiment

    .data
    .balign 4
t4_hazard_value:
    .word 0x12345678
