// near miss: 60/67, loop-entry b delay slot filled from target in original
#include "common.h"
struct B_000DAA30 {
    u32 x0;
    u32 x4;
    char x8[0x34 - 0x8];
    s32 x34;
    s32 x38;
    s32 x3C;
};
struct T_000DAA30 {
    s32 x0;
    u32 x4;
    char pad8[0x14 - 0x8];
    B_000DAA30* x14;
};
extern "C" void func_000DA7C0(T_000DAA30* t, void* a, s32 b, s32 c, s32 d, u32 i);
extern "C" void func_000D6700(void* p);
extern "C" void func_000DAC00(T_000DAA30* t);
inline void Del_000DAA30(B_000DAA30* p) {
    if (p) func_000D6700(p);
}
inline void Del2_000DAA30(B_000DAA30*& p) {
    if (p) {
        func_000D6700(p);
        p = 0;
    }
}
extern "C" s32 func_000DAA30(T_000DAA30* t) {
    if (!t->x14) return 1;
    s32 done;
    u32 end;
    u32 i;
    i = t->x14->x0;
    end = i + t->x14->x4;
    if (t->x4 < end) end = t->x4;
    done = 0;
    for (; i < end; i++) {
        B_000DAA30* b = t->x14;
        func_000DA7C0(t, b->x8, b->x34, b->x38, b->x3C, i);
        t->x14->x0++;
        t->x14->x34 += 0x14;
    }
    if (t->x14->x0 >= t->x4) {
        if (t->x14) {
            Del2_000DAA30(t->x14);
        }
        done = 1;
    }
    if (done) func_000DAC00(t);
    return done;
}
