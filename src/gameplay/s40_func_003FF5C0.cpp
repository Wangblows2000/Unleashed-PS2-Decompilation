#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_003D8780(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_003FFEA0(void*);
extern "C" void func_00400180(void*, int);
extern "C" void func_003D87C0(void*, int);
extern "C" void func_003D8750(void*);
extern "C" void func_003FF5C0(char* s) {
    if (func_003D8780(s + 0x218) == 0) {
        if (func_001F81F0(func_001F9D00(s + 0xC0), 0.5f)) {
            func_003FFEA0(s);
            func_00400180(s, 1);
            func_003D87C0(s + 0x218, 0);
            func_003D8750(s + 0x218);
            s[0x228] = 1;
            s[0x229] = 0;
        }
    }
}
