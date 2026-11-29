#include "common.h"
class UnkVirt_00260020 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(f32 f, int* a, int* b); };
struct S { char pad[0x40]; UnkVirt_00260020** tab; char pad2[4]; int idx; char pad3[0x84-0x4C]; f32 f; };
struct It { int a, b; };
extern "C" int func_00260020(S* s) { It it; s->tab[s->idx]->v4(s->f, &it.b, &it.a); return it.a; }
