#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
extern "C" char* D_00872F48;
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0() {}
    C_0084A2C0(void* s) { func_001F9760(this, s); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93A0(const C_0084A2C0& a);
extern "C" void func_00485710(char* t) {
    C_0084A2C0 a(D_00872F48 + 0xF0);
    f32 d = func_001F93A0(func_000ED2F0(a, func_001F9D00(t + 0xC0)));
    if (d <= *(f32*)(t + 0x1A0)) {
        t[0x218] = 1;
        t[0x219] = 0;
    }
}
