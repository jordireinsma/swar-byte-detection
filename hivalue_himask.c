#include <stdint.h>
#include <stdio.h>

uint64_t detect_bytes_jordi_(uint64_t v) {
    const uint64_t ones = 0x0101010101010101U;
    const uint64_t high = 0x8080808080808080U;
    uint64_t mask10 = ((v ^ 0x1010101010101010U) | high) - ones;
    uint64_t mask23 = ((v ^ 0x2323232323232323U) | high) - ones;
    uint64_t maskFE = ((v ^ 0xFEFEFEFEFEFEFEFEU) | high) - ones;
    uint64_t mask = high & ~(mask10 & mask23 & maskFE) & ~v;
    return mask;
}

#define haszero(v) (((v) - 0x0101010101010101U) & ~(v) & 0x8080808080808080U)
uint64_t detect_bytes_lemire(uint64_t v) {
    uint64_t mask10 = v ^ 0x1010101010101010U;
    uint64_t mask23 = v ^ 0x2323232323232323U;
    uint64_t maskFE = v ^ 0xFEFEFEFEFEFEFEFEU;
    uint64_t mask = haszero(mask10) | haszero(mask23) | haszero(maskFE);
    return mask;
}

// aqrit's fails all detections

// uint64_t detect_bytes_aqrit_(uint64_t v) {
//     const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
//     uint64_t vlow = v & x7F;
//     uint64_t mask10 = (vlow ^ 0x1010101010101010U) + x7F;
//     uint64_t mask23 = (vlow ^ 0x2323232323232323U) + x7F;
//     uint64_t maskFE = (vlow ^ 0xFEFEFEFEFEFEFEFEU) + x7F;
//     uint64_t mask = ~(v | (mask10 & mask23 & maskFE) | x7F);
//     return mask;
// }

#define TEST_FUNC(func, in, out)                                               \
    do {                                                                       \
        uint64_t _res = func(in);                                              \
        if (_res != (out)) {                                                   \
            printf("FAIL: input = %016llx, %-6s = %016llx, out = %016llx\n",   \
                   (unsigned long long)(in), #func, (unsigned long long)_res,  \
                   (unsigned long long)(out));                                 \
        }                                                                      \
    } while (0)

int main() {
    struct testcase {
        uint64_t input, output;
    };
    struct testcase tests[] = {
        // match 0x10 on all bytes
        {0x1010101010101010U, 0x8080808080808080U},
        // match 0x23
        {0x2323000023230000U, 0x8080000080800000U},
        // match 0xFE, jordi fails
        {0xFEFE0000000000FEU, 0x8080000000000080U},
        // no matches
        {0x0011112400770032U, 0x0000000000000000U},
        // bytes >= 0x80, 0x90 is ok
        {0x0000909010100000U, 0x0000000080800000U},
        // bytes >= 0x80, 0x80 is ok
        {0x0000808010100000U, 0x0000000080800000U},
        // bytes >= 0x80, 0x81 is ok
        {0x0000818110100000U, 0x0000000080800000U},
        // bytes >= 0x80, 0xFF is ok
        {0x0000FFFF10100000U, 0x0000000080800000U},
    };

    int n = sizeof(tests) / sizeof(tests[0]);
    for (int i = 0; i < n; i++) {
        uint64_t in = tests[i].input, out = tests[i].output;
        TEST_FUNC(detect_bytes_jordi_, in, out);
        TEST_FUNC(detect_bytes_lemire, in, out);
        // aqrit fails all detections
        // TEST_FUNC(detect_bytes_aqrit_, in, out);
    }
    printf("end\n");
    return 0;
}
