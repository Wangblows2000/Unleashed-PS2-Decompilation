#include "common.h"
struct R_002ED320 {
    char pad0[0x68];
    f32 f68;
};
extern "C" R_002ED320* func_002ED320(void);
extern "C" s32 func_0039CC40(void* p);
extern "C" void func_008D1D70(void* o, s32 a, s32 b);
extern "C" void func_008D22E0(void* o, s32 a);
struct O_008DB4A0 {
    char pad0[0x594];
    void* p594;
    char pad598[0xA12 - 0x598];
    u8 bA12;
    char padA13[0xA19 - 0xA13];
    u8 bA19;
    char padA1A[0xA1E - 0xA1A];
    u8 bA1E;
    char padA1F[0xA88 - 0xA1F];
    s32 iA88;
    char padA8C[0x10B0 - 0xA8C];
    s32 i10B0;
};
struct S_008DB4A0 {
    char pad0[4];
    f32 f4;
    f32 f8;
};
extern "C" void CStateDeath_vfunc00_ENM_NIGH(S_008DB4A0* s, O_008DB4A0* o) {
    o->iA88 = 0;
    if (o->i10B0 == 0) {
        s32 t = func_0039CC40(o->p594);
        s32 f = 0;
        switch (t) {
        case 40:
        case 14:
        case 11:
            f = 1;
            break;
        }
        s32 a;
        if (o->bA12) {
            if (f) {
                a = 14;
            } else {
                a = 13;
            }
        } else if (f) {
            a = 14;
        } else {
            a = 13;
        }
        func_008D1D70(o, a, 0);
        s->f4 = 0.0f;
    } else {
        s->f4 = func_002ED320()->f68;
    }
    o->bA19 = 0;
    s->f8 = 1.0f;
    func_008D22E0(o, 1);
    o->bA1E = 0;
}
