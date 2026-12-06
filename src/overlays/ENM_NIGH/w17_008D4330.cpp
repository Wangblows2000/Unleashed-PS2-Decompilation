/* w17: ENM_NIGH 0x008D4330, 240 bytes. Choose between three state ids for a sub-object at +0xAB0: a fixed one when a global flag is set, one for a helper hit, else one of two arguments depending on whether the planar distance to a target is within a limit; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern u8* D_00872F48;
s32 func_002F9570();
s32 func_002F9560();
s32 func_008D48D0(u8* self, s32 a);
void func_008DD1A0(void* p, s32 a);
CVector_ENM_NIGH func_008D2A00(void* a, void* b);
f32 func_001F93A0(CVector_ENM_NIGH* v);
}
extern "C" void func_008D4330(u8* self, s32 a, s32 b, f32 lim) {
    if (func_002F9570() != 0) {
        func_008DD1A0(self + 0xAB0, 0x13);
        return;
    }
    if (func_002F9560() != 0) {
        if (func_008D48D0(self, a) != 0) {
            func_008DD1A0(self + 0xAB0, 1);
            return;
        }
    }
    CVector_ENM_NIGH v = func_008D2A00(self + 0x520, D_00872F48 + 0xD0);
    v.y = 0.0f;
    if (func_001F93A0(&v) > lim) {
        func_008DD1A0(self + 0xAB0, b);
    } else {
        func_008DD1A0(self + 0xAB0, a);
    }
}
