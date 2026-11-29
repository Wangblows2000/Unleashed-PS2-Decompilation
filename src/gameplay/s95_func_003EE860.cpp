#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
class V16 { public: char pad[0xC]; virtual ~V16() {} };
struct W { char b[0x40]; };
extern "C" u8 D_007F5292[];
extern "C" void func_001F7FF0(W* w);
extern "C" void func_001F9D70(W* w, const C_0084A2C0& a);
extern "C" void func_001F9E60(W* w);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001FA490(W* w, void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9DD0(W* w, void* p, int a, int b);
extern "C" void func_003EE860(char* self) {
    W w;
    if (*(s16*)(D_007F5292 + ((s8)self[0x1D0] << 2)) != 0) {
        func_001F7FF0(&w);
        {
            C_0084A2C0 z(0.0f, 0.0f, 0.0f);
            func_001F9D70(&w, z);
        }
        func_001F9E60(&w);
        func_001F9D70(&w, func_001F9D00(self + 0xC0));
    } else {
        func_001FA490(&w, self + 0xC0);
    }
    func_000D9530(self + 0x190);
    func_000D9DD0(&w, self + 0x170, 0x107, 0);
}
