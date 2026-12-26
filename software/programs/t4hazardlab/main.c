// SPDX-License-Identifier: MIT
#include <stdio.h>
#include "mmio.h"

extern int experiment(void);

int main(void)
{
    bench_mark_start();
    int result = experiment();
    bench_mark_stop();
    puts(result ? "t4hazardlab: FAIL" : "t4hazardlab: PASS");
    return result;
}
