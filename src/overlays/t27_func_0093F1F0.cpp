#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct Hit {
    u8 flag; char pad[0xF];
    V n; V q; char tail[0x10];
    Hit() : flag(0), n(0.0f, 1.0f, 0.0f), q(0.0f, 0.0f, 0.0f) {}
};
extern "C" f32 D_008709B4;
extern "C" V func_008D1D10(const V& a, const V& b);
extern "C" void func_00212DD0(void* h, void* p);
extern "C" void func_002119A0(void* h, const V* v);
extern "C" void func_0020F470(void* h, f32 t);
extern "C" V func_00212E20(void* h);
extern "C" void func_00361250(void* h, void* p);
extern "C" V func_008D29C0(const V& v);
extern "C" void func_00211A00(void* h, Hit* r, const V& d, s32 a, f32 t);
extern "C" f32 func_001F96E0(const V* a, const void* b);
extern "C" void func_001F9A70(void* d, void* s, const V* n);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" V func_008D29B0(void* v, f32 s);
extern "C" void func_001F92E0(V* d, const V& s);
extern "C" V func_008D0250(void* a, const void* b);
extern "C" void func_0093F1F0(u8* o) {
    if (*(s32*)(o + 0xAD4) == 0) return;
    if (*(s32*)(o + 0xAD0)) {
        *(f32*)(o + 0xA94) = *(f32*)(o + 0xC54) * D_008709B4;
    } else {
        *(f32*)(o + 0xA94) = *(f32*)(o + 0xA94) + 2.0f * *(f32*)(o + 0xC54) * D_008709B4;
    }
    V t = func_008D1D10(*(V*)(o + 0xA90), *(V*)(o + 0xAB0));
    func_00212DD0(*(void**)(o + 0xA84), o + 0x520);
    func_002119A0(*(void**)(o + 0xA84), &t);
    func_0020F470(*(void**)(o + 0xA84), D_008709B4);
    V p = func_00212E20(*(void**)(o + 0xA84));
    func_00361250(*(void**)(o + 0xA84), o + 0xAB0);
    Hit h;
    func_00211A00(*(void**)(o + 0xA84), &h, func_008D29C0(V(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (h.flag) {
        if (func_001F96E0(&h.n, o + 0xA90) < 0.0f) {
            func_001F9A70(o + 0xA90, o + 0xA90, &h.n);
            func_001F94D0(o + 0xA90, 0.25f);
            *(s32*)(o + 0xAD0) = 1;
            func_001F92E0(&p, func_008D29B0(o + 0xA90, D_008709B4));
        }
    } else {
        *(s32*)(o + 0xAD0) = 0;
    }
    func_008D0250(o + 0x520, &p);
}
