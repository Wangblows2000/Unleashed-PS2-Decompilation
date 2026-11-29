#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_003EAB70 { public: virtual void v0(); virtual void v1(); };
struct W { char b[0x40]; };
extern "C" void func_001FA490(W* w, void* p);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_001F9CF0(void* p);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 f);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001F9D70(void* w, const C_0084A2C0& a);
extern "C" void* func_001090D0(void* self, int i);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_003EAB70(char* self) {
    ((UnkVirt_003EAB70*)(self + 0x270))->v1();
    func_001F9D70(self + 0xC0, *(C_0084A2C0*)(self + 0x2B0));
    W w;
    func_001FA490(&w, self + 0xC0);
    func_001F9D70(&w, func_000ED300(func_001F9D00(self + 0xC0), func_0016F6D0(func_001F9CF0(self + 0xC0), *(f32*)(self + 0x268))));
    func_002152F0(func_001090D0(self, 0), &w);
    func_002152F0(func_001090D0(self, 1), self + 0xC0);
    func_002152F0(func_001090D0(self, 2), self + 0xC0);
}
