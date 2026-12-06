/* w17: ENM_NIGH 0x00969DE0, 248 bytes. Copy a vector member, run a discarded vector helper (flag-dependent), flatten both vectors vertically and return their distance, minus a global float when the flag is set; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8* D_00872F48;
extern "C" CVector_ENM_NIGH func_009691D0(u8* o, s32 f);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" f32 func_001F94F0(CVector_ENM_NIGH* a, CVector_ENM_NIGH* b);
extern "C" f32 func_00969DE0(u8* self, s32 flag) {
    CVector_ENM_NIGH a(self + 0x520);
    CVector_ENM_NIGH b;
    if (flag) {
        func_008D0250(&b, func_009691D0(self, 1));
    } else {
        func_008D0250(&b, func_009691D0(self, 0));
        a.y = 0.0f;
        b.y = 0.0f;
    }
    f32 d = func_001F94F0(&b, &a);
    if (flag) d -= *(f32*)(D_00872F48 + 0x160);
    return d;
}
