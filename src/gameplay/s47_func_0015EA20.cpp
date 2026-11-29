#include "common.h"
extern "C" {
void func_0015FF60(void* a, int b);
void func_0015FC10(void* a, int b);
void func_000D6BF0(void* a);
void func_000D6700(void* a);
void func_0039C8B0(void* a);
}
struct O { char pad[0x1E8]; char** arr; unsigned n; };
static inline void m1(char* p) { if (p) { int x = *(int*)(p + 4); if (x) func_0015FF60(p, x); } }
static inline void m2(char* p) { if (p) { int x = *(int*)(p + 4); if (x) func_0015FC10(p, x); } }
static inline void d1(char* p) { if (p) m1(p); }
static inline void d2(char* p) { if (p) m2(p); }
static inline void dd(char* t) { if (t) { d1(t + 0x24); d2(t + 0x14); func_000D6BF0(t); } }
extern "C" void func_0015EA20(O* o) {
    if (o->arr) {
        for (unsigned i = 0; i < o->n; i++) {
            char* t = o->arr[i];
            if (t) {
                dd(t);
                o->arr[i] = 0;
            }
        }
    }
    if (o->arr) { func_000D6700(o->arr); o->arr = 0; }
    o->n = 0;
    func_0039C8B0(o);
}
