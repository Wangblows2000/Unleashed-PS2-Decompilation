#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct E { char pad[0x10]; C_0084A2C0 a; C_0084A2C0 b; char rest[240 - 0x30]; };
struct V { int x; int n; E* d; };
extern "C" void func_002DC590(V* v) {
    E* b = v->d;
    E* e = v->d + v->n;
    goto test;
body:
    --e;
    e->~E();
test:
    if (b < e) goto body;
    v->n = 0;
}
