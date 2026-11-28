#include "common.h"
extern "C" void func_0050F670(void* p, int a, long b, long c, long d);
struct T { char pad[0x9E]; char b9E; char pad2[0x103-0x9F]; char b103; };
struct S { char pad[0x50]; T* t; };
extern "C" void func_00513A00(S* s, int a, s8 b, s8 c, s8 d) {
    func_0050F670(s->t, a, (s8)b, (s8)c, (s8)d);
    s->t->b9E = 0;
    s->t->b103 = 1;
}
