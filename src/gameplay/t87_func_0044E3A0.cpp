#include "common.h"
class CO_000FD090_000FD0C0 { public: char pad[0x2C]; CO_000FD090_000FD0C0(); ~CO_000FD090_000FD0C0(); };
struct It { char* p; };
extern "C" void* D_00872F48;
extern "C" u32 func_001EE080(void*);
extern "C" u16* func_001EE090(void*, u32);
extern "C" void func_003B7830(void*, char*, int, const CO_000FD090_000FD0C0&);
extern "C" void func_000FD460(It, int, int, int, int);
extern "C" void func_0044E3A0(char* s) {
    int tab[12] = { 0x75E, 0x761, 0x760, 0x75D, 0x763, 0x762, 0x767, 0x75F, 0x765, 0x766, 0x764, -1 };
    u32 n = func_001EE080(D_00872F48);
    for (u32 i = 0; i < n; i++) {
        func_003B7830(*(char**)(s + 4) + 0xB0, *(char**)(*(char**)(s + 4) + 0xB8) + *(int*)(*(char**)(s + 4) + 0xB4) * 0x2C, 1, CO_000FD090_000FD0C0());
    }
    It e;
    e.p = *(char**)(*(char**)(s + 4) + 0xB8);
    for (u32 i = 0; i < n; i++) {
        u16* r = func_001EE090(D_00872F48, i);
        if (*r != 0xB) func_000FD460(e, tab[*r], 0xB, 0, 0);
        e.p += 0x2C;
    }
}
