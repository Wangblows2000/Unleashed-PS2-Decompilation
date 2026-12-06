#include "common.h"
extern "C" u8 D_00858B00[];
extern "C" void func_002BD000(void*, int);
extern "C" void func_000D2760(void*, int);
extern "C" void func_003171F0(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void func_000D2850(void*, int);
extern "C" void TObject_Destruct(void*, int);
static inline void h(char* a) { if (a) func_002BD000(a, 0); }
extern "C" void* func_00421F70(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_00858B00;
        char* s0 = *(char**)(t + 0x4C);
        if (s0) {
            int* v1 = *(int**)s0;
            v1[9] |= 1;
            char* a = s0 + 0x50;
            if (a) h(a);
            func_000D2760(s0 + 0x44, -1);
            func_003171F0(s0 + 0x24, -1);
            char* b = s0 + 4;
            if (b) func_000D2760(s0 + 0x14, -1);
            func_000D6BF0(s0);
        }
        func_000D2850(t + 0x20, -1);
        TObject_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
