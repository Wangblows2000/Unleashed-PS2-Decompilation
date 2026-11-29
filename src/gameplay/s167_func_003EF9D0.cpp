#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void* func_003F00A0();
extern "C" void func_0041FB60(void* m, int k, int f);
extern "C" void func_003D3A20(u16 id, C_0084A2C0* v, int f);
extern "C" void func_003EF9D0(char* s) {
    func_0041FB60(func_003F00A0(), *(int*)(s + 0x194), 1);
    C_0084A2C0 t = func_001F9D00(s + 0xC0);
    func_003D3A20(*(u16*)(s + 0x1E6), &t, 1);
}
