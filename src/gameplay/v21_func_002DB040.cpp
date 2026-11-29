#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F94C0(void* v);
extern "C" f32 func_001F93B0(void* v);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct E {
    s32 a;
    s32 b;
    f32 r;
    char pad0C[4];
    char c[0x10];
    f32 ex, ey, ez;
    char pad2C[4];
    char m[0xC0];
};
struct It {
    E* p;
    It(E* q) : p(q) {}
    E* operator->() const { return p; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    void operator++() { p++; }
};
struct Tbl { char b[0x40]; };
extern "C" Tbl D_00885BB0[];
struct S { char pad[0x18]; s32 n; E* d; It begin() { return It(d); } It end() { return It(d + n); } };
extern "C" C_0084A2C0 func_000ED2F0(void* m, void* v);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_001DA790(void* a, void* m);
extern "C" s32 func_002DB040(S* self, s32 unused, void* mtx, s32* out, s32 max) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    s32 count = 0;
    s32 n = 0;
    for (It it = self->begin(); it != self->end(); ++it) {
        func_000DB420(a, func_000ED2F0(mtx, it->c));
        if (func_001F93B0(&a) <= it->r) {
            func_000DB420(b, func_001DA790(it->m, mtx));
            if (!(b.x < -it->ex) && !(it->ex < b.x) &&
                !(b.y < -it->ey) && !(it->ey < b.y) &&
                !(b.z < -it->ez) && !(it->ez < b.z)) {
                if (n < max) {
                    out[n] = it->b + (s32)&D_00885BB0[it->a];
                    n++;
                }
                count++;
            }
        }
    }
    if (count == 0) {
        f32 best = 3.0f;
        E* bp = 0;
        if (count == 0) for (It it = self->begin(); it != self->end(); ++it) {
            func_000DB420(b, func_001DA790(it->m, mtx));
            f32 ax = fabsf(b.x);
            f32 ay = fabsf(b.y);
            f32 az = fabsf(b.z);
            f32 mn;
            if (ax < ay) { if (ax < az) mn = ax; else mn = az; }
            else { if (ay < az) mn = ay; else mn = az; }
            if (mn < best) { bp = it.p; best = mn; }
        }
        if (best < 3.0f) {
            out[0] = bp->b + (s32)&D_00885BB0[bp->a];
            return 1;
        }
        return 0;
    }
    return count;
}
