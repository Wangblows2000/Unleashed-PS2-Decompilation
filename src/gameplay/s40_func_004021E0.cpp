#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void func_00402370(void*);
extern "C" void func_004026E0(void*);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_004021E0(char* s) {
    if (*(u8*)(s + 0x220) != 5) {
        if (func_001F81F0(func_001F9D00(s + 0xC0), *(f32*)(s + 0x228))) {
            func_00402370(s);
            func_004026E0(s);
            if (*(u8*)(s + 0x220) == 0) {
                func_003D83D0(s + 0x1F8, 0.0f);
                func_003D84C0(s + 0x1F8, 1.0f);
            }
            *(u8*)(s + 0x221) = 1;
            *(u8*)(s + 0x222) = 0;
        }
    }
}
