#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" s32 D_008709F4;
extern "C" char* D_00872CE8;
extern "C" void* func_00164070();
extern "C" void func_002AC030(char*);
extern "C" void func_00517E30(C_0084A2C0*, char*);
extern "C" void* func_00299DC0(void*);
extern "C" void func_003BAB40(void*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, f32*);
extern "C" f32 func_000F6AF0(char*);
extern "C" void func_000F6370(void*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, f32);
extern "C" void func_000F68B0(void*, f32, f32);
extern "C" void func_002ABCD0(char* s) {
    void* o = func_00164070();
    func_002AC030(s);
    C_0084A2C0 a; func_00517E30(&a, s + 0x80);
    C_0084A2C0 b; func_00517E30(&b, s + 0x8C);
    C_0084A2C0 c; func_00517E30(&c, s + 0x98);
    f32 f = 0.0054931640625f * (f32)D_008709F4;
    void* p = *(void**)(D_00872CE8 + 0x6F8);
    if (p) {
        void* q = func_00299DC0(p);
        if (q) func_003BAB40(q, &a, &b, &c, &f);
    }
    func_000F6370(o, &a, &b, &c, func_000F6AF0(s));
    func_000F68B0(o, 0.0174532887f * f, func_000F6AF0(s));
}
