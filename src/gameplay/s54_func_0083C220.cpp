#include "common.h"
extern "C" char D_00885580[];
extern "C" char D_00885570[];
extern "C" char D_008855C0[];
extern "C" char D_008855B0[];
extern "C" void CVector_Construct36(void*);
extern "C" void func_000FC6E0(void*, s32*, s32*);
extern "C" void CVector_Destruct2();
extern "C" void func_000FC700();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083C220() {
    s32 a, b;
    CVector_Construct36(D_00885580);
    func_00539F80(D_00885580, CVector_Destruct2, D_00885570);
    func_000FC6E0(D_008855C0, &a, &b);
    func_00539F80(D_008855C0, func_000FC700, D_008855B0);
}
