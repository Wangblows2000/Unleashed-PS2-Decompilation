#include "common.h"
class R { public: virtual void v0(); virtual void v1(); int rc; };
struct Obj { char pad[0x18]; int f18; };
struct In { int flags; union { Obj* o; s32 i; f32 f; } u; };
struct Var {
    int flags;
    union { f32 f; s32 i; R* p; } u;
};
extern "C" void SQVM_Push(void* self, In* in);
extern "C" s32 func_001572A0(void*, void*, int, int, Var*);
extern "C" s32 func_0014E080(In* in);
extern "C" void func_00135B70(void* self, char* fmt, s32 v);
extern "C" char D_007AC0C0[];
static inline void rel(Var* v) { if (v->flags & 0x8000000) { if (--v->u.p->rc == 0) v->u.p->v1(); } }
extern "C" s32 SQVM_NegateOp(char* self, Var* out, In* in) {
    switch (in->flags) {
    case 0x05000002: {
        s32 n = -in->u.i;
        rel(out);
        out->u.i = n;
        out->flags = 0x05000002;
        return 1;
    }
    case 0x05000004: {
        f32 f = -in->u.f;
        rel(out);
        out->u.f = f;
        out->flags = 0x05000004;
        return 1;
    }
    case 0x0A000020: case 0x0A000080: case 0x0A008000:
        if (in->u.o->f18 != 0) {
            SQVM_Push(self, in);
            if (func_001572A0(self, in->u.o, 4, 1, (Var*)(self + 0x58))) {
                Var* src = (Var*)(self + 0x58);
                f32 of = out->u.f;
                int ofl = out->flags;
                out->u.f = src->u.f;
                out->flags = src->flags;
                if (out->flags & 0x8000000) out->u.p->rc++;
                if (ofl & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
                return 1;
            }
        }
        break;
    }
    func_00135B70(self, D_007AC0C0, func_0014E080(in));
    return 0;
}
/* SQVM_NegateOp was func_0014D0F0 (address 0x0014D0F0); evidence: analysis/naming/names.csv */
