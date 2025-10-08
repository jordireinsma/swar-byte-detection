Suppose we have a 64-bit value like this: `0x7A'20'13'BB`

And we want to detect if any of the bytes is a `0x13`

One way to do it is checking every byte individually like this:

```c
bool has_byte_0x13(uint64_t v) {
    for (int i = 0; i < 8; i++) {
        uint8_t byte = v & 0xFF;       // extract last byte
        if (byte == 0x13) return true; // compare
        v >>= 8;                       // shift to next byte
    }
    return false;
}
```

Is there a way to check the whole 64-bit value all at once? Yes:

```c
bool has_byte_0x13(uint64_t v) {
    uint64_t mask = v ^ 0x1313131313131313U;
    mask = (mask - 0x0101010101010101U) & ~mask & 0x8080808080808080U;
    return mask != 0;
}
```

This is a [SWAR technique](https://en.wikipedia.org/wiki/SWAR#Finding_zero_bytes), which is better explained on that link. This repo is about comparing techniques that can do that for many bytes to be detected all at once as efficiently as possible.

Most tricks rely on storing information on the upper bit of each byte (`0x80` is the first byte value with that bit set). If we know that the byte that we wanna detect and/or the bytes on the input value are lower than `0x80` we can shrink the amont of operations required.

I split the algorithms into 3 categories:
- [lowvalue_lowmask](lowvalue_lowmask.c) Only work if the input and the special bytes are lower than `0x80`
- [hivalue_lowmask](hivalue_lowmask.c) Only work if the special bytes are lower, the input can be anything
- [hivalue_himask](hivalue_himask.c) Work on any input and any special byte

Every time the constraint gets relaxed, the amount of operations necessary increases

The techniques being compared were taken from these sources:
https://github.com/lemire/despacer/blob/master/src/despacer.c#L176
https://stackoverflow.com/questions/79764782/how-to-clear-specific-byte-values-inside-a-64-bit-value-without-looping
