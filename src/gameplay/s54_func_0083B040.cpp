#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" char D_00880300[];
extern "C" char D_008802F0[];
extern "C" char D_00880320[];
extern "C" char D_00880310[];
extern "C" void func_001F94C0(void*);
extern "C" void func_000DB3D0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083B040() {
    *(void**)(D_00880300 + 0xC) = D_0084A2C0;
    func_001F94C0(D_00880300);
    func_00539F80(D_00880300, func_000DB3D0, D_008802F0);
    *(void**)(D_00880320 + 0xC) = D_0084A2C0;
    func_001F94C0(D_00880320);
    func_00539F80(D_00880320, func_000DB3D0, D_00880310);
}
