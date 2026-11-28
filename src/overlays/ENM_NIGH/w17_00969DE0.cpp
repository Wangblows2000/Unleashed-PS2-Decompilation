/* w17: ENM_NIGH 0x00969DE0, 248 bytes. Copy a vector member, run a discarded vector helper (flag-dependent), flatten both vectors vertically and return their distance, minus a global float when the flag is set; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
extern "C" void func_001F94C0(void* v);
struct C_00866548 {
    f32 x; f32 y; f32 z;
    C_00866548() { func_001F94C0(this); }
    C_00866548(void* src) { func_001F9760(this, src); }
    virtual ~C_00866548() {}
};
extern "C" u8* D_00872F48;
extern "C" C_00866548 func_009691D0(u8* o, s32 f);
extern "C" C_00866548 func_008D0250(void* a, const C_00866548& b);
extern "C" f32 func_001F94F0(C_00866548* a, C_00866548* b);
extern "C" f32 func_00969DE0(u8* self, s32 flag) {
    C_00866548 a(self + 0x520);
    C_00866548 b;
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
