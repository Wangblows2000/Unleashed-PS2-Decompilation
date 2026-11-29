#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" s32 func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_004CA2E0(void*);
extern "C" void func_004CA410(void*);
class CC_0041EEF0 { public: char pad[0x180]; CC_0041EEF0(const C_0084A2C0&, int); };
extern "C" void func_004CA210(char* self) {
    if (func_001F81F0(func_001F9D00(self + 0xC0), 0.5f)) {
        func_004CA2E0(self);
        func_004CA410(self);
        new CC_0041EEF0(func_001F9D00(self + 0xC0), 0);
        *(u16*)(self + 4) |= 1;
    }
}
