#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void func_004D4200(void*, s32);
extern "C" void* func_001090D0(void*, s32);
extern "C" void func_00215630(void*, s32);
extern "C" void func_002153F0(void*, C_0084A2C0*);
extern "C" void func_004D3F60(void*);
extern "C" void func_004D3E00(void*);
extern "C" void func_004D3BC0(char* s) {
    func_004D4200(s, 0);
    if (*(s32*)(s + 0x1B0) != 0) {
        *(s32*)(s + 0x208) = 1;
        func_00215630(func_001090D0(s, 0), 0);
        C_0084A2C0 v(0.0f, 0.0f, 0.0f);
        func_002153F0(func_001090D0(s, 0), &v);
    } else {
        func_004D3F60(s);
        func_004D3E00(s);
        *(s32*)(s + 0x208) = 4;
    }
}
