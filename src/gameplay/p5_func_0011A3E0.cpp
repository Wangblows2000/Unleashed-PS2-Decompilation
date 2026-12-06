#include "common.h"
class R11A3E0 { public: virtual void v0(); virtual void v1(); int rc; };
struct D11A3E0 { char pad[0x18]; R11A3E0* delegate; };
struct O11A3E0 { int type; union { D11A3E0* d; R11A3E0* p; } u; };
struct P11A3E0 {
    int type;
    R11A3E0* p;
    P11A3E0(R11A3E0* t) {
        type = 0x0A000020;
        p = t;
        if (type & 0x8000000) p->rc++;
    }
    ~P11A3E0() {
        if (type & 0x8000000) { if (--p->rc == 0) p->v1(); }
    }
};
struct V11A3E0 { char pad[0x34]; s32 stackbase; };
extern "C" O11A3E0 D_00872DC0;
extern "C" char D_007AACB8[];
extern "C" s32 sq_throwerror(void* v, const char* s);
extern "C" void SQVM_Push(void* v, const void* o);
extern "C" O11A3E0* func_00157770(V11A3E0* v, s32 idx);
extern "C" O11A3E0* func_00157790(V11A3E0* v, s32 idx);
extern "C" s32 sq_getdelegate(V11A3E0* v, s32 idx) {
    O11A3E0* self = idx >= 0 ? func_00157790(v, idx + v->stackbase - 1) : func_00157770(v, idx);
    switch (self->type) {
    case 0x0A000020:
    case 0x0A000080:
        if (!self->u.d->delegate) {
            SQVM_Push(v, &D_00872DC0);
            break;
        }
        {
            P11A3E0 t(self->u.d->delegate);
            SQVM_Push(v, &t);
        }
        break;
    default:
        return sq_throwerror(v, D_007AACB8);
    }
    return 0;
}
/* sq_getdelegate was func_0011A3E0 (address 0x0011A3E0); evidence: analysis/naming/names.csv */
