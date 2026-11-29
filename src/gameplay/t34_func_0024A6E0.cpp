#include "common.h"
struct T { char pad[0x18]; s32* tab; };
struct S { char pad[0x560]; T* t; char pad2[0x264C - 0x564]; s32 v; };
extern "C" void func_0024A6E0(S* s, s32 i) { s->v = s->t->tab[i]; }
