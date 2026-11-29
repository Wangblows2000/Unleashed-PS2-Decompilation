#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_003D36F0(u16 id, C_0084A2C0* v);
extern "C" void func_003EF920(char* s) {
    C_0084A2C0 t = func_001F9D00(s + 0xC0);
    func_003D36F0(*(u16*)(s + 0x1E6), &t);
}
