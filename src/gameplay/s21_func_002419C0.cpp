#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_002419C0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(s32 a, s32 b, s32 c, s32 d); };
extern "C" void* func_00168CE0(void* s);
extern "C" s32 func_001D8930(void* p);
extern "C" C_0084A2C0 func_0016FF70(s32 a);
extern "C" C_0084A2C0 func_000DB420(s32 a, C_0084A2C0* v);
struct S2419C0 { char pad[0x61]; u8 f61; };
extern "C" s32 func_002419C0(S2419C0* s, UnkVirt_002419C0* o, s32 a, s32 b, s32 c, s32 d) {
    o->v12(a, b, c, d);
    if (func_001D8930(func_00168CE0(s))) {
        if (s->f61) {
            C_0084A2C0 v = func_0016FF70(c);
            func_000DB420(c, &v);
        }
    }
    return 1;
}
