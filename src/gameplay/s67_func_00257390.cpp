#include "common.h"
extern "C" void func_00257450(void*);
extern "C" void func_00239550(void*, int);
extern "C" void func_00259C10(void*, int);
extern "C" void func_000D6BF0(void*);
static inline void m1(char* m) { if (m) { if (m) { int a = *(int*)(m + 4); if (a) func_00259C10(m, a); } } }
static inline void m2(char* s) { if (s) { if (s) { if (s) { void* a = *(void**)(s + 8); if (a) func_000D6BF0(a); } } } }
extern "C" char* func_00257390(char* s, s16 flag) {
    if (s) {
        func_00257450(s);
        func_00239550(s + 0x1C, -1);
        m1(s + 0xC);
        m2(s);
        if (flag > 0) func_000D6BF0(s);
    }
    return s;
}
