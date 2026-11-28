/* w22: ENM_DAY 0x008F2160. Like func_008F20F0: copies of this+0x520 and of the argument, copies f32 at +4 across, builds a temporary via func_008D0AE0, reads a float (func_001F93A0) and returns (dt <= value). Roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct C_008621F8 {
    u32 unk0;
    f32 unk4;
    u32 unk8;
    C_008621F8(const void* s) { func_001F9760(this, s); }
    C_008621F8(const C_008621F8& s) { func_001F9760(this, &s); }
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, void* p);
extern "C" f32 func_001F93A0(const C_008621F8* n);
extern "C" s32 func_008F2160(u8* self, const void* a, f32 dt) {
    C_008621F8 x1(self + 0x520);
    C_008621F8 x2(a);
    x2.unk4 = x1.unk4;
    f32 v;
    {
        C_008621F8 t = func_008D0AE0(x2, self + 0x520);
        C_008621F8 n(t);
        v = func_001F93A0(&n);
    }
    return (u8)(dt <= v);
}
