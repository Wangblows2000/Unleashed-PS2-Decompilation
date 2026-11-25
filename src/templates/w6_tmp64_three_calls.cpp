// Family template: a 64-byte local (likely a 4x4 float matrix) filled by func_@A0@(&tmp, this + @N0@),
// then func_@A1@(this + @N1@, &tmp) and func_@A2@(this + @N1@, this + @N2@). Meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6M64
#define DEF_W6M64
struct W6M64 {
    f32 m[16];
};
#endif
extern "C" void func_@A0@(W6M64* out, void* src);
extern "C" void func_@A1@(void* dst, W6M64* m);
extern "C" void func_@A2@(void* dst, void* src);
extern "C" void func_@SELF@(u8* self) {
    W6M64 tmp;
    func_@A0@(&tmp, self + @N0@);
    func_@A1@(self + @N1@, &tmp);
    func_@A2@(self + @N1@, self + @N2@);
}
