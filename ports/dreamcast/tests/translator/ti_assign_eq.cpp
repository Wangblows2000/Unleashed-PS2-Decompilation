// i27 host test (tools/gamelink.py 128-bit rewrite): the quadword value type with the member-wise operator= gives the
// same bytes as the trivial one (a 16-byte block copy) for every assignment form the decomp units use: copy from
// another object, from a converting constructor (= 0, = -1, = v), self assignment, pointer-walk loops, array members.
// Both definitions are compiled here exactly as gamelink emits them (OLD / NEW below). Exit 0 = identical memory.
// g++ -O2 -o ti_assign_eq tests/translator/ti_assign_eq.cpp && ./ti_assign_eq
#include <stdint.h>
#include <stdio.h>
#include <string.h>
namespace o {
struct __attribute__((aligned(16))) V { unsigned long long lo, hi; V() {} V(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {} };
}
namespace n {
struct __attribute__((aligned(16))) V { unsigned long long lo, hi; V() {} V(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {} V &operator=(const V &o) { lo = o.lo; hi = o.hi; return *this; } };
}
static_assert(sizeof(o::V) == sizeof(n::V) && alignof(o::V) == alignof(n::V), "layout");
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint64_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
template <class V> static void run(uint8_t *m, uint64_t seed) {   // one fixed sequence of operations over m[4096]
    rs = seed;
    V *q = (V *)(void *)m;
    for (int it = 0; it < 20000; it++) {
        unsigned a = rnd() % 256, b = rnd() % 256, k = rnd() % 8, c = rnd() % 8;
        switch (k) {
        case 0: q[a] = q[b]; break;                                    // copy (s54 0x537D40 / s19 0x538210 loops)
        case 1: q[a] = 0; break;                                       // *(V*)p = 0 (s19 0x536D80, s54 0x536B00)
        case 2: q[a] = -1; break;
        case 3: q[a] = (long long)rnd(); break;
        case 4: q[a] = q[a]; break;                                    // self
        case 5: { V *d = q + a, *s = q + b; int n2 = 1 + c; if (a + n2 > 256 || b + n2 > 256) break;
                  do { *d = *s; s++; d++; } while (--n2); break; }      // overlapping walks included
        case 6: { V t; t = q[b]; q[a] = t; break; }
        case 7: { struct P { V x[2]; } *p = (P *)(void *)(q + (a & ~1u)); p->x[0] = p->x[1]; break; }
        }
    }
}
int main(void) {
    static uint8_t a[4096] __attribute__((aligned(16))), b[4096] __attribute__((aligned(16)));
    int bad = 0;
    for (uint64_t seed = 1; seed <= 64; seed++) {
        rs = seed * 0x2545F4914F6CDD1Dull;
        for (int i = 0; i < 4096; i++) a[i] = b[i] = (uint8_t)rnd();
        run<o::V>(a, seed); run<n::V>(b, seed);
        if (memcmp(a, b, sizeof a)) { printf("FAIL seed %llu\n", (unsigned long long)seed); bad++; }
    }
    printf("ti_assign_eq: 64 seeds x 20000 assignments: %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
