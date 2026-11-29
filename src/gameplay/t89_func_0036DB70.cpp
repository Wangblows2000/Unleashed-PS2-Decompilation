#include "common.h"
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_000F98C0(void*, const void*);
struct CO_000DCC90_000D2760 {
    char b[0xC];
    CO_000DCC90_000D2760(char* s) { func_000DCC90(this, s); }
    CO_000DCC90_000D2760(const CO_000DCC90_000D2760& o) { func_000F98C0(this, &o); }
    ~CO_000DCC90_000D2760() { func_000D2760(this, -1); }
};
struct G { char pad[0x369C]; s32 f369C; s32 f36A0; };
extern "C" s32 func_00119AD0(void*);
extern "C" void func_001192E0(void*, s32, char**);
extern "C" void func_0036D590(void*, CO_000DCC90_000D2760, s32*);
extern "C" void func_0036D7A0(void*, CO_000DCC90_000D2760, s32*);
extern "C" void func_0036C300(void*, s32, s32);
extern "C" G* func_00420340();
extern "C" s32 func_0036DB70(void* o, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 3) {
        s32 x;
        s32 y;
        char* a = 0;
        if (n >= 2) func_001192E0(L, 2, &a);
        CO_000DCC90_000D2760 sa(a);
        char* b = 0;
        if (n >= 3) func_001192E0(L, 3, &b);
        CO_000DCC90_000D2760 sb(b);
        func_0036D590(o, sa, &x);
        func_0036D7A0(o, sb, &y);
        func_0036C300(o, x, y);
        return 0;
    } else {
        s32 v = func_00420340()->f369C;
        func_0036C300(o, v, func_00420340()->f36A0);
        return 0;
    }
}
