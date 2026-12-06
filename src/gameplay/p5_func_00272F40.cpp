#include "common.h"
#pragma cplusplus off
void func_002676B0(void* p, s32 a, void* s);
void func_004E3970(s32 a);
struct P_00272F40 {
    char pad0[4];
    s32 m4;
    char pad8[0x28];
    s32 m30;
    char pad34[0x13];
    u8 m47;
    char pad48[7];
    u8 m4F;
    char pad50[0x14];
    f32 m64;
};
static inline s32 isA(struct P_00272F40* p) { return p->m64 > 0.0f; }

static inline u8 isB(struct P_00272F40* p) { return isA(p) || p->m47 == 1; }
s32 func_00272F40(struct P_00272F40* p, u8* s) {
    if (isB(p)) return 0;
    if (p->m30 != 0) {
        func_002676B0(p, 2, s);
        s[0x394] |= 1;
        p->m4F = 1;
        func_004E3970(1);
        return 1;
    }
    if (*(f32*)(s + 0x2EC0) > *(f32*)(s + 0x13F0)) {
        if (p->m4 != 2) {
            func_002676B0(p, 2, s);
            p->m4F = 0;
            func_004E3970(0);
            return 1;
        }
    }
    return 0;
}
