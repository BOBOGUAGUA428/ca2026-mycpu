// SPDX-License-Identifier: MIT
#include <stdint.h>
#include <stdio.h>
#include "mmio.h"

#define WRITE_CSR(csr, v)                                             \
    __asm__ volatile(".option push\n.option arch, +zicsr\ncsrw " #csr \
                     ", %0\n.option pop"                              \
                     :                                                \
                     : "r"((uint32_t) (v))                            \
                     : "memory")
#define READ_CSR(csr)                                                         \
    ({                                                                        \
        uint32_t n;                                                           \
        __asm__ volatile(".option push\n.option arch, +zicsr\ncsrr %0, " #csr \
                         "\n.option pop"                                      \
                         : "=r"(n));                                          \
        n;                                                                    \
    })
#define ZERO_COUNTER(csr)     \
    do {                      \
        WRITE_CSR(csr, 0);    \
        WRITE_CSR(csr##h, 0); \
    } while (0)

// The inline DIVU is deliberately explicit, so GCC cannot replace the eight
// divisions by multiplication or eliminate them. Each result feeds the next.
__attribute__((noinline, noclone)) uint32_t t3_work(uint32_t value,
                                                    uint32_t divisor)
{
    for (uint32_t i = 0; i < 8; ++i) {
        uint32_t q;
#if defined(__riscv_m) || defined(__riscv_div) || defined(__riscv_muldiv)
        __asm__ volatile("divu %0, %1, %2"
                         : "=r"(q)
                         : "r"(value), "r"(divisor));
#else
        q = value / divisor;
#endif
        value = q + 17u + i;
    }
    return value;
}

extern uint32_t t3_measure_early(uint32_t, uint32_t);
extern uint32_t t3_measure_late(uint32_t, uint32_t);

static void setup(void)
{
    WRITE_CSR(mie, 0);
    WRITE_CSR(mcountinhibit, 0x7fd);
    WRITE_CSR(mhpmevent3, HPM_EVENT_DIVIDER_BUSY);
    WRITE_CSR(mhpmevent4, HPM_EVENT_TAKEN_BRANCH);
    WRITE_CSR(mhpmevent5, HPM_EVENT_TRAP_TAKEN);
    WRITE_CSR(mhpmevent6, HPM_EVENT_LOAD_USE_STALL);
    WRITE_CSR(mhpmevent7, HPM_EVENT_FLUSH_BUBBLE);
    WRITE_CSR(mhpmevent8, HPM_EVENT_INSTRUCTION_WAIT);
    WRITE_CSR(mhpmevent9, HPM_EVENT_DATA_WAIT);
    WRITE_CSR(mhpmevent10, HPM_EVENT_OTHER);
    ZERO_COUNTER(mcycle);
    ZERO_COUNTER(minstret);
    ZERO_COUNTER(mhpmcounter3);
    ZERO_COUNTER(mhpmcounter4);
    ZERO_COUNTER(mhpmcounter5);
    ZERO_COUNTER(mhpmcounter6);
    ZERO_COUNTER(mhpmcounter7);
    ZERO_COUNTER(mhpmcounter8);
    ZERO_COUNTER(mhpmcounter9);
    ZERO_COUNTER(mhpmcounter10);
}

static void report(const char *phase, uint32_t result)
{
    printf(
        "phase=%s result=%lu cycles=%lu instret=%lu "
        "events=%lu,%lu,%lu,%lu,%lu,%lu,%lu,%lu\n",
        phase, (unsigned long) result, (unsigned long) READ_CSR(mcycle),
        (unsigned long) READ_CSR(minstret),
        (unsigned long) READ_CSR(mhpmcounter3),
        (unsigned long) READ_CSR(mhpmcounter4),
        (unsigned long) READ_CSR(mhpmcounter5),
        (unsigned long) READ_CSR(mhpmcounter6),
        (unsigned long) READ_CSR(mhpmcounter7),
        (unsigned long) READ_CSR(mhpmcounter8),
        (unsigned long) READ_CSR(mhpmcounter9),
        (unsigned long) READ_CSR(mhpmcounter10));
}

int main(void)
{
    setup();
    uint32_t early = t3_measure_early(1234567u, 7u);
    report("early", early);
    setup();
    uint32_t late = t3_measure_late(1234567u, 7u);
    report("late", late);
    return early == 28u && late == 28u ? 0 : 1;
}
