#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CO_008D2510_008D3660 {
    char pad[0x10];
    CO_008D2510_008D3660(const char* s);
    ~CO_008D2510_008D3660();
};
extern void* D_00872F58;
extern "C" void* D_00872FA4;
extern "C" void* D_00872FAC;
extern "C" const char* const D_0093F668[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCylinderShape_Construct(H* p, const V4& a, const V4& b, f32 r, f32 m);
extern "C" void func_0023AD20(void* t);
extern "C" void func_0023AD70(void* t, CO_008D2510_008D3660* s, void* o, void* d, void* q);
extern "C" void func_0023B0A0(void* t, s32 f);
inline H* MakeShape(char* t) {
    H* p = func_00552A30(D_00872F58, 0x60, 0x26);
    p->sz = 0x60;
    if (p) {
        V4 b(0.0f, 0.0f, -0.225f, 0.0f);
        V4 a(0.0f, 0.0f, 0.225f, 0.0f);
        p = (H*)hkpCylinderShape_Construct(p, a, b, *(f32*)(t + 0x658), 0.05f);
    }
    return p;
}
extern "C" void func_008EF8A0(char* t) {
    func_0023AD20(t);
    *(void**)(t + 0x594) = MakeShape(t);
    {
        CO_008D2510_008D3660 s(D_0093F668[0]);
        func_0023AD70(t, &s, *(void**)(t + 0x594), D_00872FA4, t + 0x4D0);
    }
    {
        CO_008D2510_008D3660 s(D_0093F668[0]);
        func_0023AD70(t, &s, *(void**)(t + 0x594), D_00872FAC, t + 0x4D0);
    }
    func_0023B0A0(t, 1);
}
