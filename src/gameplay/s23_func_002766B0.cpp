#include "common.h"
class B { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
extern "C" char D_008771D0[];
extern "C" char D_00881250[];
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_000D3120(void*, int);
extern "C" void func_002766B0(char* self) {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00881250);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    ((B*)(self + 8))->v1();
}
