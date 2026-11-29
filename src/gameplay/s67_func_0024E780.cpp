#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F93C0(void*);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0&, f32);
extern "C" int func_001EF220(void*);
extern "C" C_0084A2C0 func_000ED2F0(int, const C_0084A2C0&);
extern "C" void func_002535F0(void*, const C_0084A2C0&);
extern "C" void func_001F92E0(void*, void*);
extern f32 D_00870268;
extern "C" void func_0024E780(char* p, char* q) {
    int flag = 0;
    if (*(int*)(q + 0x20) == 0x2000000A) flag = 1;
    if (flag && *(u8*)(p + 0x380)) {
        C_0084A2C0 a = func_001F93C0(q + 0x10);
        C_0084A2C0 c = func_000ED2F0(func_001EF220(p), func_0016F6E0(a, D_00870268));
        func_002535F0(p + 0x580, c);
        p[0x386] = 1;
    } else {
        func_001F92E0(p + 0x1DF0, q + 0x10);
        p[0x385] = 1;
    }
}
