#include "common.h"
struct BS { char pad[8]; u32* w; };
extern "C" void func_002D4DB0(BS* d, u32* s, u32 b, u32 e, u32 o) {
    u32 n;
    for (; b != e; b += n, o += n) {
        u32 sb = b & 31;
        u32 db = o & 31;
        n = e - b;
        if (32 - sb < n) n = 32 - sb;
        if (32 - db < n) n = 32 - db;
        u32 m = ~0u << sb;
        u32 hi = 32 - ((b + n) & 31);
        u32 mm = ~0u;
        if (hi < 32) mm = ~0u >> hi;
        m &= mm;
        u32 v = m & s[b >> 5];
        if (sb < db) {
            v <<= db - sb;
            m <<= db - sb;
        } else if (db < sb) {
            v >>= sb - db;
            m >>= sb - db;
        }
        u32* p = &d->w[o >> 5];
        *p = *p & ~m;
        *p = *p | v;
    }
}
