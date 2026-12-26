// SPDX-License-Identifier: MIT
    .text
    .balign 4
    .globl t5_vga_loop
    .type t5_vga_loop, @function
t5_vga_loop:
    .globl t5_vga_store
t5_vga_store:
    sw a1, 0(a0)
    addi a2, a2, -1
    bnez a2, t5_vga_store
    .globl t5_vga_done
t5_vga_done:
    ret
    .size t5_vga_loop, .-t5_vga_loop

    .balign 4
    .globl t5_ram_loop
    .type t5_ram_loop, @function
t5_ram_loop:
    .globl t5_ram_store
t5_ram_store:
    sw a1, 0(a0)
    addi a2, a2, -1
    bnez a2, t5_ram_store
    .globl t5_ram_done
t5_ram_done:
    ret
    .size t5_ram_loop, .-t5_ram_loop
