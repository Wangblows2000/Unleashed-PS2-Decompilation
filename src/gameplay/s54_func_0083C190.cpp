#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" char D_00885520[];
extern "C" char D_00885510[];
extern "C" char D_00885540[];
extern "C" char D_00885530[];
extern "C" void func_001F94C0(void*);
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083C190() {
    *(void**)(D_00885520 + 0xC) = D_0084A2C0;
    func_001F94C0(D_00885520);
    func_00539F80(D_00885520, CVector_Destruct, D_00885510);
    *(void**)(D_00885540 + 0xC) = D_0084A2C0;
    func_001F94C0(D_00885540);
    func_00539F80(D_00885540, CVector_Destruct, D_00885530);
}
