#include "common.h"
extern "C" s32 func_003EF1B0(void* p);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_002F39C0(void* p);
extern "C" void func_002F39E0(void* p, void* s);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* s);
class CC_003EE670 { public: char pad[0x1DC]; virtual void v0() {} CC_003EE670(s32 a, C_0084A2C0 v); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_003EEF40(u8* self) {
    self[0x1E4] = 0;
    self[0x1E5] = *(s32*)(self + 0x1A0);
    *(s16*)(self + 0x1E6) = *(s32*)(self + 0x1A4);
    if (func_003EF1B0(self)) self[0x1E4] = 0; else self[0x1E4] = 1;
    *(void**)(self + 0x1E8) = new CC_003EE670(((s8*)self)[0x1E5], func_001F9D00(self + 0xC0));
    func_002F39C0(self + 0x1EC);
    func_002F39E0(self + 0x1EC, self + 0xC0);
}
