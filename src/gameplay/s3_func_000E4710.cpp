#include "common.h"
class V { public: char pad[0x1C]; virtual ~V(); };
struct S { char p[0x14]; V* c; };
extern "C" void func_000E4710(S* s) {
    while (s->c) delete s->c;
}
