#include "common.h"
extern "C" char D_008771D0[];
extern "C" char D_0087FDD0[];
extern "C" char D_0075B000[];
extern "C" void* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_DisplayerBase { public: char pad[0x2C]; CC_DisplayerBase(void*, void*, void*); };
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* func_000D3110(void*, int);
extern "C" void func_000D2B00(void*, int, int);
inline void* getS() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_0087FDD0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
extern "C" void func_0017AA40(char* self) {
    if (*(void**)(self + 0x11C) == 0) {
        CC_DisplayerBase* o = new CC_DisplayerBase(self, func_000D3110(getS(), 2), D_0075B000);
        *(void**)(self + 0x11C) = o;
        func_000D2B00(o, 2, 0x12C);
    }
}
