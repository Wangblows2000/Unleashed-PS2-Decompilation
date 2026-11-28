#include "common.h"
class V80 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32 f); };
struct S12C { char pad[0x364]; f32 f; char pad2[0x374-0x368]; V80* o; };
extern "C" void func_004E2080(S12C* s) {
    if (s->o) s->o->v11(s->f);
}
