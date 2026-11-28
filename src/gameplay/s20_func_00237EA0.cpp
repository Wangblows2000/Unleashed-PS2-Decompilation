#include "common.h"
extern "C" void func_000D23E0(void* p, int f);
extern "C" void func_00235170(void* p, int f);
extern "C" void func_002351E0(void* p, void* q);
extern "C" void func_000D6BF0(void* p);
struct O { int a; void* b; };
static inline void m1(char* t) { char* a = t + 0x1C; if (a) { if (a) func_000D23E0(a, 0); } }
static inline void m2(char* t) { char* a = t + 0x10; if (a) { if (a) func_00235170(a, 0); } }
static inline void m3(O* t) { if (t) { if (t) { if (t->b) func_002351E0(t, t->b); } } }
static inline void mid(O* t) { if (t) { m1((char*)t); m2((char*)t); m3(t); } }
static inline void dd(O* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void func_00237EA0(O* p) { dd(p); }
