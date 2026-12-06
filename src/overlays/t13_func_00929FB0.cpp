#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, const void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_NIGH() {}
};
class CO_000FE1A0_000FD0C0 {
public:
    char pad[0x14];
    s32 f14;
    char pad2[0x30 - 0x18];
    CO_000FE1A0_000FD0C0(void* p);
    ~CO_000FE1A0_000FD0C0();
};
struct CC_005182E0 { char b[0x40]; CC_005182E0(void* p); };
typedef CC_005182E0 Mtx;
struct VecList { char pad[0x10]; CVector_ENM_NIGH v[3]; };
struct S {
    char pad0[0x9F8];
    s32 f9F8;
    char pad1[0x1070 - 0x9FC];
    CVector_ENM_NIGH v[3];
};
extern "C" void* D_008732BC;
extern "C" void* D_00872CE8;
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void* func_000FDA10(void* p, s32 n);
extern "C" void func_002EF650(void* a, s32 b);
extern "C" void func_002EF800(void* a, s32 b, s32 c);
extern "C" void* func_000F01A0(void* p);
extern "C" VecList* func_002EF7F0();
extern "C" CVector_ENM_NIGH func_008D0240(const Mtx& m, const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(void* p, const CVector_ENM_NIGH& c);
extern "C" void func_00929FB0(S* self) {
    void* o = func_001F7C90(1, 0x26);
    CO_000FE1A0_000FD0C0 a(func_000FDA10(func_000FDA10(o, 4), 1));
    func_002EF650(D_008732BC, a.f14);
    CO_000FE1A0_000FD0C0 b(func_000FDA10(func_000FDA10(o, 4), 0));
    func_002EF800(D_008732BC, b.f14, self->f9F8);
    Mtx m(func_000F01A0(D_00872CE8));
    for (u32 i = 0; i < 3; i++) {
        CVector_ENM_NIGH v;
        CVector_ENM_NIGH w(func_002EF7F0()->v[i]);
        func_008D0250(&v, func_008D0240(m, w));
        func_008D0250(&self->v[i], v);
    }
}
