#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" CVector func_001F9D00(void*);
extern "C" s32 func_001F81F0(const CVector&, f32);
extern "C" void func_001EE790(void*, int);
extern "C" void func_004DE990(void*, int);
extern "C" void func_004DEAB0(void*);
extern void* D_00872F48;
class CC_GimRingGet { public: char pad[0x180]; CC_GimRingGet(const CVector&, int); };
extern "C" void func_004DE8C0(char* self) {
    if (func_001F81F0(func_001F9D00(self + 0xC0), 1.0f)) {
        func_001EE790(D_00872F48, 1);
        func_004DE990(self, 0);
        func_004DEAB0(self);
        new CC_GimRingGet(func_001F9D00(self + 0xC0), 0);
        self[0x204] = 0;
        self[0x205] = 0;
    }
}
