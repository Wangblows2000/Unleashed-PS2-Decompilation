/* w22: ENM_DAY 0x008F2160. Like func_008F20F0: copies of this+0x520 and of the argument, copies f32 at +4 across, builds a temporary via func_008D0AE0, reads a float (func_001F93A0) and returns (dt <= value). Roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct CVector_ENM_DAY {
    u32 unk0;
    f32 unk4;
    u32 unk8;
    CVector_ENM_DAY(const void* s) { func_001F9760(this, s); }
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* p);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY* n);
extern "C" s32 func_008F2160(u8* self, const void* a, f32 dt) {
    CVector_ENM_DAY x1(self + 0x520);
    CVector_ENM_DAY x2(a);
    x2.unk4 = x1.unk4;
    f32 v;
    {
        CVector_ENM_DAY t = func_008D0AE0(x2, self + 0x520);
        CVector_ENM_DAY n(t);
        v = func_001F93A0(&n);
    }
    return (u8)(dt <= v);
}
