// Family template: copy the vector at self+@N0@ into a temporary (vptr C_00866548, copy via func_001F9760); if flag,
// zero temp.y and out->y; return thr <= func_001F94F0(out, temp). TENTATIVE roles. 140 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F9760(void* self, const void* v);
struct C_00866548 {
    f32 x;
    f32 y;
    f32 z;
    C_00866548(const void* v) { func_001F9760(this, v); }
    virtual ~C_00866548() {}
};
extern "C" f32 func_001F94F0(void* pos, const C_00866548& v);
extern "C" bool func_@SELF@(u8* self, C_00866548* out, f32 thr, s32 flag) {
    C_00866548 v(self + @N0@);
    if (flag) {
        v.y = 0;
        out->y = 0;
    }
    return thr <= func_001F94F0(out, v);
}
