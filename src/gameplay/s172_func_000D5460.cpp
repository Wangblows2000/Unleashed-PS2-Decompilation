#include "common.h"
extern "C" int func_000D5570(void*);
extern "C" void* func_000D5630(void*);
extern "C" void* func_000D59A0(void*, int);
extern "C" void* func_000D5460(char* s, int n, int f) { if (n < 0x35 && func_000D5570(s + 0x18)) return func_000D5630(s + 0x18); void* p; if (!f) goto B; p = func_000D59A0(s, n); goto E; B: p = func_000D59A0(s, n); E: return p; }
