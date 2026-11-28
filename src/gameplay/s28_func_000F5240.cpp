#include "common.h"
struct X { char pad[4]; };
extern "C" void func_000F9A80(void* out, void* m, void** b, void** a);
extern "C" void func_000FAAB0(void* m, void* x);
extern "C" void func_000FA5F0(void* m, void* x);
extern "C" void func_000D6BF0(void* p);
static inline void d1(char* m) {
    if (m) {
        if (m) {
            if (m) {
                char out[4];
                void* b;
                void* a;
                a = m + 4;
                b = *(void**)(m + 8);
                func_000F9A80(out, m, &b, &a);
            }
        }
    }
}
static inline void d2(char* m) {
    if (m) {
        if (m) {
            void* x = *(void**)(m + 4);
            if (x) func_000FAAB0(m, x);
        }
    }
}
static inline void d3(char* m) {
    if (m) {
        if (m) {
            void* x = *(void**)(m + 4);
            if (x) func_000FA5F0(m, x);
        }
    }
}
extern "C" char* func_000F5240(char* s, s16 flags) {
    if (s) {
        d1(s + 0x2C);
        d2(s + 0x1C);
        d3(s);
        if (flags > 0) func_000D6BF0(s);
    }
    return s;
}
