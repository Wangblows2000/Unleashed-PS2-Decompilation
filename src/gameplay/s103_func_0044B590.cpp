#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; char p[0x30]; };
extern "C" f32 D_00870894;
extern "C" char* func_001090D0(char*, int);
extern "C" void func_00214F30(char*, int);
extern "C" void func_001FA300(W*, f32);
extern "C" C_0084A2C0 func_001DA790(W*, int);
extern "C" void func_002151C0(char*, const C_0084A2C0&, int);
extern "C" void func_0044B590(char* self, int a, int b) {
    unsigned i = 0;
    goto test;
body:
    {
        W w;
        func_00214F30(func_001090D0(self, i), a);
        unsigned d = i - (*(unsigned*)(self + 0x170) >> 1);
        func_001FA300(&w, D_00870894 * (f32)d);
        func_002151C0(func_001090D0(self, i), func_001DA790(&w, b), a);
        i++;
    }
test:
    if (i < *(unsigned*)(self + 0x170)) goto body;
}
