#include "common.h"
class UnkVirt_00135D70 {
public:
    virtual void v0();
    virtual void v1();
    s32 rc;
};
union U { f32 f; s32 i; UnkVirt_00135D70* obj; };
struct Raw { u32 type; U u; };
struct Val : Raw {
    Val(u32 t, const U& v) { type = t; u = v; if (type & 0x08000000) u.obj->rc++; }
    ~Val() { if (type & 0x08000000) { if (--u.obj->rc == 0) u.obj->v1(); } }
};
extern "C" char D_007AB760[];
extern "C" char D_007AB768[];
extern "C" char* func_00149EE0(void*, s32);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" double func_00688688(f32);
extern "C" s32 func_0013EB80(void*, char*, s32);
extern "C" char* func_0014E080(Val*);
struct S { char pad[0x80]; void* vm; };
extern "C" s32 func_00135D70(S* s, Raw* o) {
    u32 ty = o->type;
    switch (ty) {
    case 0x08000010:
        return o->u.i;
    case 0x05000002:
        func_00681230(func_00149EE0(s->vm, 0x33), D_007AB760, o->u.i);
        return func_0013EB80(s->vm, func_00149EE0(s->vm, -1), -1);
    case 0x05000004:
        func_00681230(func_00149EE0(s->vm, 0x33), D_007AB768, func_00688688(o->u.f));
        return func_0013EB80(s->vm, func_00149EE0(s->vm, -1), -1);
    default: {
        Val t(ty, o->u);
        return func_0013EB80(s->vm, func_0014E080(&t), -1);
    }
    }
}
