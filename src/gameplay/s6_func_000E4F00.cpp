#include "common.h"
class P { public: char pad[0x1C]; virtual ~P(); };
struct S { char pad[0x14]; P* p; char pad2[0x10]; int a[19]; };
extern "C" void func_000E4F00(S* s) {
    while (s->p) delete s->p;
    for (int i = 0; i < 19; i++) s->a[i] = 0;
}
