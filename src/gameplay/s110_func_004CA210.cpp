#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" CVector func_001F9D00(void*);
extern "C" s32 func_001F81F0(const CVector&, f32);
extern "C" void GimRing2_SendMsgTakeObject(void*);
extern "C" void func_004CA410(void*);
class CC_GimRingGet { public: char pad[0x180]; CC_GimRingGet(const CVector&, int); };
extern "C" void func_004CA210(char* self) {
    if (func_001F81F0(func_001F9D00(self + 0xC0), 0.5f)) {
        GimRing2_SendMsgTakeObject(self);
        func_004CA410(self);
        new CC_GimRingGet(func_001F9D00(self + 0xC0), 0);
        *(u16*)(self + 4) |= 1;
    }
}
