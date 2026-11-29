#include "common.h"
extern "C" char D_00898130[];
extern "C" char D_00898120[];
extern "C" char D_00898190[];
extern "C" char D_00898180[];
extern "C" void func_000FC6E0(void*, s32*, s32*);
extern "C" void func_000FC700();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083DA40() {
    s32 a, b, c, d;
    func_000FC6E0(D_00898130, &a, &b);
    func_00539F80(D_00898130, func_000FC700, D_00898120);
    func_000FC6E0(D_00898190, &c, &d);
    func_00539F80(D_00898190, func_000FC700, D_00898180);
}
