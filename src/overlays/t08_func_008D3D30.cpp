#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M40 { f32 m[16]; };
struct Q10 { f32 q[4]; };
extern "C" u8 D_00972C80[];
extern "C" u8 D_00972C90[];
extern "C" CVector_ENM_NIGH func_008D0250(void*, const CVector_ENM_NIGH&);
extern "C" void func_008DD1A0(void*, s32);
extern "C" void func_008D2480(void*, s32);
extern "C" s32 func_0039CCF0(void*, void*, M40*, s32);
extern "C" void func_001F9E60(M40*);
extern "C" void func_001FA500(M40*, void*, const M40*);
extern "C" CVector_ENM_NIGH func_001F9D00(const M40&);
extern "C" void func_00278B40(void*, const CVector_ENM_NIGH&);
extern "C" Q10 func_001F8B90(const M40&);
extern "C" void func_00278BB0(void*, const Q10&);
extern "C" s32 func_008D3D30(u8* self, u8* msg) {
    {
        CVector_ENM_NIGH d = func_008D0250(self + 0xCC0, **(CVector_ENM_NIGH**)(msg + 0x10));
    }
    if ((*(CVector_ENM_NIGH**)(msg + 0x10))->y <= 1.0f && *(s32*)(msg + 0x14) == 0 && *(u8*)(msg + 0x18) == 0) {
        *(s32*)(self + 0xCC4) = 0;
    }
    *(s32*)(self + 0xA48) = *(s32*)(msg + 0x14);
    *(u8*)(self + 0xA1D) = *(u8*)(msg + 0x18);
    *(u8*)(self + 0xA1A) = 0;
    func_008DD1A0(self + 0xAB0, 0x11);
    if (*(u8*)(self + 0xA1D) > 0) {
        func_008D2480(self, 2);
    }
    M40 m;
    if (func_0039CCF0(*(void**)(self + 0x594), *(s32*)(self + 0xDD0) == 0 ? D_00972C80 : D_00972C90, &m, 0)) {
        func_001F9E60(&m);
        M40 w;
        func_001FA500(&w, self + 0xD90, &m);
        func_00278B40(self, func_001F9D00(w));
        func_00278BB0(self, func_001F8B90(w));
    }
    return 1;
}
