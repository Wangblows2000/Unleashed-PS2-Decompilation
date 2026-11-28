#include "common.h"
extern "C" void func_00399E70(void* a, void* b, s32 c);
extern "C" void func_00399D50(void* a, void* b);
extern "C" char* func_0039B6B0(void* t, u16* p) {
    u32 v = *p;
    if ((v & 0xC000) == 0x4000) {
        s32 k;
        switch (v & 0x3000) {
        case 0x1000: k = 0; break;
        case 0x2000: k = 1; break;
        case 0x3000: k = 2; break;
        }
        func_00399E70(t, p + 1, k);
        return (char*)p + 6;
    }
    func_00399D50(t, p + 1);
    return (char*)p + 10;
}
