#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct E20 { f32 f; char pad[16]; };
extern "C" E20 D_00767618[];
extern "C" s32 func_004D3CB0(void*);
extern "C" void* func_001090D0(void*, s32);
extern "C" void func_00214DA0(void*, void*);
extern "C" void func_004D3900(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" s32 func_001F81F0(C_0084A2C0*, f32);
extern "C" void func_004D4010(void*);
extern "C" void func_004D3D00(void*);
extern "C" void func_004D3830(char* s) {
    s32 r = 1;
    if (func_004D3CB0(s)) {
        r = 0;
        func_00214DA0(func_001090D0(s, 0), s + 0xC0);
        if (*(s32*)(s + 0x1A0) != 2) func_004D3900(s);
        s32 c;
        {
            C_0084A2C0 a = func_001F9D00(s + 0xC0);
            c = func_001F81F0(&a, D_00767618[*(s32*)(s + 0x1A0)].f);
        }
        if (c) func_004D4010(s);
        func_004D3D00(s);
    }
    if (r) *(s32*)(s + 0x208) = 3;
}
