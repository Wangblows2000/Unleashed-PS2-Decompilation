#include "common.h"
struct RB { virtual ~RB(); virtual void Release(); };
struct RC : RB { u32 ref; };
union U { f32 f; RC* p; int i; };
struct Obj {
    u32 type;
    U val;
    Obj& operator=(const Obj& o) {
        u32 ot = type;
        U ov = val;
        val = o.val;
        type = o.type;
        if (type & 0x08000000) val.p->ref++;
        if ((ot & 0x08000000) && --ov.p->ref == 0) ov.p->Release();
        return *this;
    }
};
extern "C" int func_0014DF20(u32 t);
static inline u32 tp(const Obj& o) { return o.type; }
extern "C" void func_00135B70(void* v, const char* fmt, ...);
extern "C" int func_0013EF10(RC* a, RC* b);
extern "C" char D_007AC270[];
extern "C" char D_007AC290[];
extern "C" char D_007AC2B0[];
extern "C" int func_0014FE80(void* v, Obj* dst, Obj* a, Obj* b) {
    u32 at = tp(*a);
    if (at != 0x0A000020) {
        func_00135B70(v, D_007AC270, func_0014DF20(a->type));
        return 0;
    }
    switch (tp(*b)) {
    case 0x0A000020:
        if (!func_0013EF10(a->val.p, b->val.p)) {
            func_00135B70(v, D_007AC290);
            return 0;
        }
        break;
    case 0x01000001:
        func_0013EF10(a->val.p, 0);
        break;
    default:
        func_00135B70(v, D_007AC2B0, func_0014DF20(b->type));
        return 0;
    }
    *dst = *a;
    return 1;
}
