#!/usr/bin/env python3
"""cf_blob initializer (tests/mem/cold/coldfuncs.c): 8192 xorshift32 words (seed 0x12345678), then 8192 pattern words.
Must match tests/mem/coldtest.c blob_word()."""
x, w = 0x12345678, []
for i in range(16384):
    if i < 8192:
        x ^= (x << 13) & 0xFFFFFFFF; x ^= x >> 17; x ^= (x << 5) & 0xFFFFFFFF
        w.append(x)
    else:
        w.append(((i * 0x9E3779B9) & 0xFFFFFFFF) >> 20)
print('#define CF_BLOB_INIT ' + ','.join('0x%x' % v for v in w))
