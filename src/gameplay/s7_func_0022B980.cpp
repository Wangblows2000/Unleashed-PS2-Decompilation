#include "common.h"
extern "C" void func_000D6BF0(void*);
struct S { char pad[8]; void* p; };
static inline void dt(S* t) { if (t) { if (t->p) func_000D6BF0(t->p); } }
static inline void mid(S* t) { if (t) dt(t); }
static inline void dd(S* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void func_0022B980(S** o) { dd(o[6]); }
