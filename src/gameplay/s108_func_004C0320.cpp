#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F8160(int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D82C0(void*, int);
extern "C" void func_003D82F0(void*, int);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003D8760(void*);
extern "C" int func_002C5D30(int, C_0084A2C0*, int, int, f32);
extern "C" void func_004C0320(char* s) {
    if (func_001F8160(*(int*)(s + 0x1B0))) {
        if (func_001F8160(*(int*)(s + 0x1B0))) {
            func_003D82B0(s + 0x1F4, 0);
            func_003D83D0(s + 0x1F4, 0.0f);
            func_003D82C0(s + 0x1F4, 0);
            func_003D82F0(s + 0x1F4, 0);
            func_003D84C0(s + 0x1F4, 1.0f);
            *(u8*)(s + 0x265) = 1;
            if (*(u8*)(s + 0x267) == 0) {
                *(int*)(s + 0x278) = 0;
                func_003D8760(s + 0x254);
            }
            C_0084A2C0 v = func_001F9D00(s + 0xC0);
            *(int*)(s + 0x2F0) = func_002C5D30(0xE0AAE, &v, 0, 0, 0.0f);
        }
    }
}
