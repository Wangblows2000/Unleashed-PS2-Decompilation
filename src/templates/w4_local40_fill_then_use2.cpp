// Family template: build a 0x40-byte temporary with func_@A0@(&tmp), then call func_@A1@(this, this, &tmp).
// Real names and types unknown (64-byte temporary, e.g. a 4x4 matrix).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4MTX44
#define DEF_W4MTX44
struct W4Mtx44 {
    f32 m[16];
};
#endif
extern "C" void func_@A0@(W4Mtx44* out);
extern "C" void func_@A1@(void* dst, void* src, W4Mtx44* m);
extern "C" void func_@SELF@(void* self) {
    W4Mtx44 tmp;
    func_@A0@(&tmp);
    func_@A1@(self, self, &tmp);
}
