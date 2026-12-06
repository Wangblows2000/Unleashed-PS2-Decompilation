// near miss: 61/72, bool merge: andi before bnez instead of andi in bnel slots
#include "common.h"
struct P_272790 {
    char pad0[0x37C];
    u8 b37C;
    u8 b37D;
    u8 b37E;
};
struct O_272790 {
    char pad0[0x2C];
    s32 n2C;
    char pad30[0x47 - 0x30];
    u8 b47;
    char pad48[0x64 - 0x48];
    f32 f64;
};
extern "C" s32 func_0024E9D0(P_272790*);
extern "C" void func_002676B0(O_272790*, s32, P_272790*);
extern "C" bool func_00272790(O_272790* o, P_272790* p, s32* out) {
    if (p->b37C) {
        if (func_0024E9D0(p) == 1) p->b37E = 0;
        if (o->n2C != 0) {
            bool a = o->f64 > 0.0f;
            if (!a) a = o->b47 == 1;
            if (a) {
                func_002676B0(o, 0, p);
            } else if (p->b37E) {
                func_002676B0(o, 2, p);
            } else {
                func_002676B0(o, 1, p);
            }
        } else {
            func_002676B0(o, 0, p);
        }
        if (p->b37E) *out = 9;
        else *out = 15;
        return true;
    }
    return false;
}
