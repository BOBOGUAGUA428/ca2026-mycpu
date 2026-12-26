// SPDX-License-Identifier: MIT
    .text
    .globl experiment
    .type experiment, @function
experiment:
    li t0, 32
    .globl t4_serial_loop
t4_serial_loop:
    addi t0, t0, -1
    .globl t4_serial_read
t4_serial_read:
    csrr t1, mhpmcounter7
    .globl t4_serial_use
t4_serial_use:
    addi t2, t1, 1
    .globl t4_serial_branch
t4_serial_branch:
    bnez t0, t4_serial_loop
    .globl t4_serial_done
t4_serial_done:
    li a0, 0
    ret
    .size experiment, .-experiment
