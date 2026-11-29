#include "common.h"
struct S12_0036F800 { u32 w0; char c[4]; u32 p; };
extern "C" char D_007EBE28[];
extern "C" int func_00119AD0(void*);
extern "C" void func_001192E0(void*, int, const char**);
extern "C" void func_000DCC90(void*, const char*);
extern "C" int func_00100740(void*, void*);
extern "C" char* func_00420340();
extern "C" void func_000D2760(void*, s32);
extern "C" int func_0036F800(char* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 2) {
        const char* s = 0;
        if (n >= 2) func_001192E0(L, 2, &s);
        S12_0036F800 str;
        func_000DCC90(&str, s);
        if (func_00100740(&str, D_007EBE28) == 0) {
            self[0xA008] = 1;
        } else {
            int st = *(int*)(func_00420340() + 0x3CC0);
            if (st != 2 && st != 1) self[0xA008] = 0;
        }
        func_000D2760(&str, -1);
        return 0;
    }
    if (n == 1) {
        int st = *(int*)(func_00420340() + 0x3CC0);
        if (st != 2 && st != 1) self[0xA008] = 0;
        return 0;
    }
    return -1;
}
