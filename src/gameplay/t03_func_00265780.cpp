#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct E { C_0084A2C0 v; char pad[0x10]; };
struct Arr { s32 f0; s32 n; E* data; };
static inline void destroy(E* p) { p->~E(); }
extern "C" void func_00265780(Arr* a) {
    E* b = a->data;
    E* p = b + a->n;
    while (b < p) { --p; destroy(p); }
    a->n = 0;
}
