#include "common.h"
struct Tag {};
struct A { Tag t; const u32* p; A(Tag x, const u32* q) : t(x), p(q) {} } __attribute__((aligned(8)));
extern "C" void func_0010A300(void*, A);
extern "C" void func_002838E0(char* s, u32 k) { Tag tg; func_0010A300(s + 4, A(tg, &k)); }
