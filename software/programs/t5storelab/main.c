// SPDX-License-Identifier: MIT
#include <stdint.h>
#include <stdio.h>
#include "mmio.h"

extern void t5_vga_loop(volatile uint32_t *addr,
                        uint32_t value,
                        unsigned count);
extern void t5_ram_loop(volatile uint32_t *addr,
                        uint32_t value,
                        unsigned count);

static volatile uint32_t ram_word;

int main(void)
{
    volatile uint32_t *palette =
        (volatile uint32_t *) (uintptr_t) (VGA_BASE + VGA_PALETTE + 4u);
    const uint32_t value = 0x00123456u;
    bench_mark_start();
    t5_vga_loop(palette, value, 32);
    bench_mark_stop();
    bench_mark_start();
    t5_ram_loop(&ram_word, value, 32);
    bench_mark_stop();
    int ok = *palette == value && ram_word == value;
    puts(ok ? "t5storelab: PASS" : "t5storelab: FAIL");
    return !ok;
}
