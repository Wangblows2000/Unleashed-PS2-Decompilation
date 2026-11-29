#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void func_002F39F0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9DD0(void*, void*, int, int);
extern "C" void func_001F7FF0(void*);
extern "C" void func_001F9D70(void*, const C_0084A2C0&);
extern "C" void func_001F9E60(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_004C4410(char* self) {
    if (*(u8*)(self + 0x264)) {
        char obj[0x40];
        func_002F39F0(self + 0x26C);
        func_000D9530(self + 0x1C4);
        func_000D9DD0(self + 0xC0, self + 0x1A4, 0x101, 0);
        func_001F7FF0(obj);
        func_001F9D70(obj, C_0084A2C0(0.0f, 0.0f, 0.0f));
        func_001F9E60(obj);
        func_001F9D70(obj, func_001F9D00(self + 0xC0));
        func_000D9530(self + 0x224);
        func_000D9DD0(obj, self + 0x204, 0x101, 0);
    }
}
