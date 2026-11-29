#include "common.h"
struct N { s32 a; N* next; s32 v; };
struct It { N* p; };
struct S { char pad[0x15C]; N* head; };
extern "C" s32 func_00109970(S* s, u32 n) { It it; it.p = s->head; for (u32 i = 0; i < n; i++) it.p = it.p->next; return it.p->v; }
