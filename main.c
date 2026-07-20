#include <stdio.h>
#include "benchmark.h"

int main(void) {
    printf("=== Generic Queue Benchmark ===\n");
    run_int_queue();
    run_str_queue();
    return 0;
}
