/* w22: ENM_DAY 0x008F20F0. Builds a 16-byte name-like temporary via func_008D0AE0(arg, this+0x520), copies it, reads a float from the copy (func_001F93A0) and returns (dt <= value). The scope ends before the comparison, as in the original. Roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct C_008621F8 {
    u32 unk0[3];
    C_008621F8(const C_008621F8& s) { func_001F9760(this, &s); }
    C_008621F8() {}
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
extern "C" C_008621F8 func_008D0AE0(s32 a, void* p);
extern "C" f32 func_001F93A0(const C_008621F8* n);
extern "C" s32 func_008F20F0(u8* self, s32 a, f32 dt) {
    f32 v;
    {
        C_008621F8 t = func_008D0AE0(a, self + 0x520);
        C_008621F8 n(t);
        v = func_001F93A0(&n);
    }
    return (u8)(dt <= v);
}
