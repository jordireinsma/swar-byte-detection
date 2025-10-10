#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "freqcount.c"

const uint64_t TESTSIZE = 20000000ULL;

static inline uint64_t ns_time() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
}

#define RUN_BENCH(name, setup, f, setdown)                                     \
    do {                                                                       \
        const char txt[] = "AAAAAAAA"                                          \
                           "CCCCCCCC"                                          \
                           "XXXXXXXX"                                          \
                           "ABCDXXXX"                                          \
                           "XXXXDCBA"                                          \
                           "AABBCCDD"                                          \
                           "BBBCCCDD"                                          \
                           "DXXXXXXA"                                          \
                           "XXBXXAXX"                                          \
                           "XXCXX";                                            \
        size_t size = sizeof(txt) - 1;                                         \
        volatile int result = 0;                                               \
        uint64_t start = ns_time();                                            \
        do {                                                                   \
            setup;                                                             \
        } while (0);                                                           \
        for (uint64_t i = 0; i < TESTSIZE; i++) {                              \
            int res;                                                           \
            do {                                                               \
                f;                                                             \
                res = result;                                                  \
            } while (0);                                                       \
            result = res;                                                      \
        }                                                                      \
        do {                                                                   \
            setdown;                                                           \
        } while (0);                                                           \
        uint64_t end = ns_time();                                              \
        printf("%-12s = %13.2f ops/s", name,                                   \
               (double)TESTSIZE * 1e9 / (end - start));                        \
        printf(", result: %d\n", result);                                      \
    } while (0)

#define BENCH_SWAR_N_MASKS(n)                                                  \
    do {                                                                       \
        size_t count;                                                          \
        uint64_t *blocks;                                                      \
        RUN_BENCH(                                                             \
            "swar_mask_" #n, { blocks = str_to_u64s(txt, size, &count); },     \
            { result = count_bytes_##n(blocks, count); }, { free(blocks); });  \
    } while (0)

void bench_count_swar() {
    BENCH_SWAR_N_MASKS(1);
    BENCH_SWAR_N_MASKS(2);
    BENCH_SWAR_N_MASKS(4);
    BENCH_SWAR_N_MASKS(5);
    BENCH_SWAR_N_MASKS(8);
    BENCH_SWAR_N_MASKS(9);
}

void bench_count_swar_total_freq() {
    size_t count;
    uint64_t *blocks;
    RUN_BENCH(
        "swar_total_8", { blocks = str_to_u64s(txt, size, &count); },
        { result = count_bytes_total_8(blocks, count); }, { free(blocks); });
    RUN_BENCH(
        "swar_total_9", { blocks = str_to_u64s(txt, size, &count); },
        { result = count_bytes_total_9(blocks, count); }, { free(blocks); });
}

void bench_count_bytescan() {
    RUN_BENCH("byte_scan", {},
              {
                  int table[128] = {0};
                  for (size_t j = 0; j < size; j++) {
                      ++table[txt[j]];
                  }
                  result = table['A'] + table['B'] + table['C'] + table['D'];
              },
              {});
}

int main() {
    bench_count_swar();
    bench_count_swar_total_freq();
    bench_count_bytescan();
}
