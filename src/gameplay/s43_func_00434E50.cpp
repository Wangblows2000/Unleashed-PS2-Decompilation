#include "common.h"
extern "C" char D_0084A2C0[];
extern "C" void func_00539630(int, void*);
extern "C" void CVector_Destruct84();
extern "C" void func_000D6BF0(void*);
static inline void d20(char* t) { if (t) *(void**)(t + 0xC) = D_0084A2C0; }
static inline void d10(char* t) { if (t) *(void**)(t + 0xC) = D_0084A2C0; }
static inline void dd(char* t) {
    if (t) {
        if (*(int*)(t + 0x80)) {
            func_00539630(*(int*)(t + 0x80), (void*)CVector_Destruct84);
            *(int*)(t + 0x80) = 0;
        }
        if (t + 0x10) {
            d20(t + 0x20);
            d10(t + 0x10);
        }
        func_000D6BF0(t);
    }
}
extern "C" void func_00434E50(char* t) {
    char* o = *(char**)(t + 0x260);
    if (o) {
        dd(o);
        *(int*)(t + 0x260) = 0;
    }
}
