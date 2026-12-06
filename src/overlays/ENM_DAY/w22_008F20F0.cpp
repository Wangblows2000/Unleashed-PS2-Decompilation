/* w22: ENM_DAY 0x008F20F0. Builds a 16-byte name-like temporary via func_008D0AE0(arg, this+0x520), copies it, reads a float from the copy (func_001F93A0) and returns (dt <= value). The scope ends before the comparison, as in the original. Roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct CVector_ENM_DAY {
    u32 unk0[3];
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    CVector_ENM_DAY() {}
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
extern "C" CVector_ENM_DAY func_008D0AE0(s32 a, void* p);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* n);
extern "C" s32 func_008F20F0(u8* self, s32 a, f32 dt) {
    f32 v;
    {
        CVector_ENM_DAY t = func_008D0AE0(a, self + 0x520);
        CVector_ENM_DAY n(t);
        v = func_001F93A0(&n);
    }
    return (u8)(dt <= v);
}
