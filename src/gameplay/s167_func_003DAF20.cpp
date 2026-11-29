#include "common.h"
extern "C" void func_001F8130(void* p, int f);
extern "C" void func_003D83D0(void* p, f32 v);
extern "C" void func_003DAF20(char* s) {
    f32 v = *(f32*)(s + 0x274) - 0.1f;
    *(f32*)(s + 0x274) = v;
    if (v <= 0.0f) {
        *(f32*)(s + 0x274) = 0.0f;
        func_001F8130(*(void**)(s + 0x1AC), 0);
        s[0x248] = 0;
        s[0x249] = 0;
    }
    func_003D83D0(s + 0x220, *(f32*)(s + 0x274));
}
