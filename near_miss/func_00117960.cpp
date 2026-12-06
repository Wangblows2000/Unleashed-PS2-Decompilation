// near miss: 6/28, original uses $at compares (sltu at); branch on n==0 polarity
#include "common.h"
extern "C" void* func_0013EAE0(void*, u32, u32);
struct V { char pad[0x18]; void* data; u32 count; u32 cap; };
inline void resize(V* v, u32 n) { if (n < 5) return; if (n == 0) n = 4; v->data = func_0013EAE0(v->data, v->cap * 8, n * 8); v->cap = n; }
extern "C" void func_00117960(V* v) { if ((v->cap >> 2) < v->count) return; resize(v, *(volatile u32*)&v->count); }
