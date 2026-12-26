// SPDX-License-Identifier: MIT
#include <stdio.h>
#include "mmio.h"

extern int experiment(void);

int main(void)
{
    bench_mark_start();
    int result = experiment();
    bench_mark_stop();
    puts(result ? "t4seriallab: FAIL" : "t4seriallab: PASS");
    return result;
}
