#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define STR_LEN(s) (sizeof(s) - 1)

uint64_t *str_to_u64s(const char *s, const size_t size, size_t *out_count) {
    const size_t full = size >> 3;
    const size_t rem = size & 7;
    const size_t total = (size + 7) >> 3;
    uint64_t *out = malloc(total * sizeof(uint64_t));
    const uint8_t *ptr = (const uint8_t *)s;
    for (size_t i = 0; i < full; i++) {
        out[i] = *(const uint64_t *)(ptr + (i << 3));
    }
    if (rem != 0) {
        const uint64_t v = *(const uint64_t *)(ptr + (full << 3));
        out[full] = v & ((1ULL << (rem << 3)) - 1ULL);
    }
    *out_count = total;
    return out;
}

int count_bytes_1(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int a;
    a = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
    }
    return a;
}

int count_bytes_2(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int a, b;
    a = b = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
        b += __builtin_popcountll(~(maskB | x7F));
    }
    return a + b;
}

int count_bytes_4(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int a, b, c, d;
    a = b = c = d = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
        b += __builtin_popcountll(~(maskB | x7F));
        c += __builtin_popcountll(~(maskC | x7F));
        d += __builtin_popcountll(~(maskD | x7F));
    }
    return a + b + c + d;
}

int count_bytes_5(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int a, b, c, d, e;
    a = b = c = d = e = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        uint64_t maskE = (v ^ 0x4545454545454545U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
        b += __builtin_popcountll(~(maskB | x7F));
        c += __builtin_popcountll(~(maskC | x7F));
        d += __builtin_popcountll(~(maskD | x7F));
        e += __builtin_popcountll(~(maskE | x7F));
    }
    return a + b + c + d + e;
}

int count_bytes_8(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    // const uint64_t x80 = 0x8080808080808080U;
    int a, b, c, d, e, f, g, h;
    a = b = c = d = e = f = g = h = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        uint64_t maskE = (v ^ 0x4545454545454545U) + x7F;
        uint64_t maskF = (v ^ 0x4646464646464646U) + x7F;
        uint64_t maskG = (v ^ 0x4747474747474747U) + x7F;
        uint64_t maskH = (v ^ 0x4848484848484848U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
        b += __builtin_popcountll(~(maskB | x7F));
        c += __builtin_popcountll(~(maskC | x7F));
        d += __builtin_popcountll(~(maskD | x7F));
        e += __builtin_popcountll(~(maskE | x7F));
        f += __builtin_popcountll(~(maskF | x7F));
        g += __builtin_popcountll(~(maskG | x7F));
        h += __builtin_popcountll(~(maskH | x7F));
    }
    return a + b + c + d + e + f + g + h;
}

int count_bytes_9(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int a, b, c, d, e, f, g, h, i;
    a = b = c = d = e = f = g = h = i = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        uint64_t maskE = (v ^ 0x4545454545454545U) + x7F;
        uint64_t maskF = (v ^ 0x4646464646464646U) + x7F;
        uint64_t maskG = (v ^ 0x4747474747474747U) + x7F;
        uint64_t maskH = (v ^ 0x4848484848484848U) + x7F;
        uint64_t maskI = (v ^ 0x4949494949494949U) + x7F;
        a += __builtin_popcountll(~(maskA | x7F));
        b += __builtin_popcountll(~(maskB | x7F));
        c += __builtin_popcountll(~(maskC | x7F));
        d += __builtin_popcountll(~(maskD | x7F));
        e += __builtin_popcountll(~(maskE | x7F));
        f += __builtin_popcountll(~(maskF | x7F));
        g += __builtin_popcountll(~(maskG | x7F));
        h += __builtin_popcountll(~(maskH | x7F));
        i += __builtin_popcountll(~(maskI | x7F));
    }
    return a + b + c + d + e + f + g + h + i;
}

int count_bytes_total_8(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int cnt = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        uint64_t maskE = (v ^ 0x4545454545454545U) + x7F;
        uint64_t maskF = (v ^ 0x4646464646464646U) + x7F;
        uint64_t maskG = (v ^ 0x4747474747474747U) + x7F;
        uint64_t maskH = (v ^ 0x4848484848484848U) + x7F;
        uint64_t mask =
            ~((maskA & maskB & maskC & maskD & maskE & maskF & maskG & maskH) |
              x7F);
        cnt += __builtin_popcountll(mask);
    }
    return cnt;
}

int count_bytes_total_9(uint64_t *arr, const size_t size) {
    const uint64_t x7F = 0x7F7F7F7F7F7F7F7FU;
    int cnt = 0;
    for (size_t i = 0; i < size; i++) {
        const uint64_t v = arr[i];
        uint64_t maskA = (v ^ 0x4141414141414141U) + x7F;
        uint64_t maskB = (v ^ 0x4242424242424242U) + x7F;
        uint64_t maskC = (v ^ 0x4343434343434343U) + x7F;
        uint64_t maskD = (v ^ 0x4444444444444444U) + x7F;
        uint64_t maskE = (v ^ 0x4545454545454545U) + x7F;
        uint64_t maskF = (v ^ 0x4646464646464646U) + x7F;
        uint64_t maskG = (v ^ 0x4747474747474747U) + x7F;
        uint64_t maskH = (v ^ 0x4848484848484848U) + x7F;
        uint64_t maskI = (v ^ 0x4949494949494949U) + x7F;
        // uint64_t maskJ = (v ^ 0x4A4A4A4A4A4A4A4AU) + x7F;
        // uint64_t maskK = (v ^ 0x4B4B4B4B4B4B4B4BU) + x7F;
        // uint64_t maskL = (v ^ 0x4C4C4C4C4C4C4C4CU) + x7F;
        // uint64_t maskM = (v ^ 0x4D4D4D4D4D4D4D4DU) + x7F;
        // uint64_t maskN = (v ^ 0x4E4E4E4E4E4E4E4EU) + x7F;
        // uint64_t maskO = (v ^ 0x4F4F4F4F4F4F4F4FU) + x7F;
        // uint64_t maskP = (v ^ 0x5050505050505050U) + x7F;
        // uint64_t maskQ = (v ^ 0x5151515151515151U) + x7F;
        // uint64_t maskR = (v ^ 0x5252525252525252U) + x7F;
        // uint64_t maskS = (v ^ 0x5353535353535353U) + x7F;
        // uint64_t maskT = (v ^ 0x5454545454545454U) + x7F;
        // uint64_t maskU = (v ^ 0x5555555555555555U) + x7F;
        // uint64_t maskV = (v ^ 0x5656565656565656U) + x7F;
        // uint64_t maskW = (v ^ 0x5757575757575757U) + x7F;
        // uint64_t maskX = (v ^ 0x5858585858585858U) + x7F;
        // uint64_t maskY = (v ^ 0x5959595959595959U) + x7F;
        // uint64_t maskZ = (v ^ 0x5A5A5A5A5A5A5A5AU) + x7F;

        uint64_t mask = ~((maskA & maskB & maskC & maskD & maskE & maskF &
                           maskG & maskH & maskI) |
                          x7F);
        cnt += __builtin_popcountll(mask);
    }
    return cnt;
}

// int example_main() {
//     const char txt[] = "AAAAAAAA"
//                        "CCCCCCCC"
//                        "XXXXXXXX"
//                        "ABCDXXXX"
//                        "XXXXDCBA"
//                        "AABBCCDD"
//                        "BBBCCCDD"
//                        "DXXXXXXA"
//                        "XXBXXAXX"
//                        "XXCXX";
//     size_t count;
//     uint64_t *blocks = str_to_u64s(txt, sizeof(txt) - 1, &count);
//     printf("Input: \"%s\"\n", txt);
//     printf("Blocks (%zu):\n", count);
//     for (size_t i = 0; i < count; i++) {
//         printf("Block %zu: 0x%016llx\n", i, (unsigned long long)blocks[i]);
//     }
//     printf("Count: %d\n", count_bytes_4(blocks, count));
//     free(blocks);
//     return 0;
// }
