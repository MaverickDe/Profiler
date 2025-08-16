#include <stdio.h>
#include <stdint.h>

static volatile double sink;

static void heavy_loop(void) {
    for (int i = 0; i < 500000; ++i) sink += i * 0.5;
}

static uint64_t fib(uint64_t n) {
    if (n < 2) return n;
    return fib(n-1) + fib(n-2);
}

int main(void) {
    puts("start");
    heavy_loop();
    printf("fib(38) = %llu\n", (unsigned long long)fib(38));
    puts("done");
    return 0;
}