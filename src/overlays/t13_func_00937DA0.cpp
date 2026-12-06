#include "common.h"
extern "C" u8 D_00866548[];
struct Vec { f32 x, y, z; void* vp; ~Vec() { vp = D_00866548; } };
struct Rec { s32 a, b, c, d; s8 e; u8 f, g, h, i, j; s8 k; u8 l; struct { f32 m, n; } mn; };
extern "C" void CVector_Construct49(Rec* r);
extern "C" s32 func_002F37E0(void* p);
extern "C" void func_002F3740(Rec* r, s32 n);
extern "C" Vec func_008D0250(void* src, Vec* out);
extern "C" s32 func_00937DA0(char* p, char* q) {
    Vec v;
    Rec r;
    CVector_Construct49(&r);
    r.d = func_002F37E0(p + 0x1470);
    func_002F3740(&r, 1);
    if (*(s32*)(p + 0x1A0) != 1) {
        r.c = 0x10;
    } else {
        r.c = 0;
    }
    char* o = *(char**)(q + 0x10);
    *(Rec*)o = r;
    func_008D0250(o + 0x20, &v);
    return 1;
}
