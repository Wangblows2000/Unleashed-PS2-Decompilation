#include "common.h"
extern "C" void func_00235FD0(void*, int);
extern "C" void func_000D6BF0(void*);
static inline void dt(char* t) { if (t) func_00235FD0(t, 0); }
static inline void mid(char* t) { char* q = t + 4; if (q) dt(q); }
static inline void dd(char* t) { if (t) { mid(t); func_000D6BF0(t); } }
extern "C" void func_00235E40(char** o) { dd(o[6]); }
