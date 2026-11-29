#include "common.h"
class UnkVirt_00260070 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(int* a, int* b); };
struct S { char pad[0x40]; UnkVirt_00260070** tab; char pad2[4]; int idx; };
struct It { int a, b; };
extern "C" int func_00260070(S* s) { It it; UnkVirt_00260070* o = s->tab[s->idx]; it.b = 0; it.a = 0; o->v4(&it.b, &it.a); return it.a; }
