#include "common.h"
extern "C" {
void* func_0013EAD0(u32 n);
void __dla__FPv_thunk(void* p, u32 n);
}
class UnkVirt_001164D0 {
public:
    virtual ~UnkVirt_001164D0();
    virtual void v1();
    s32 ref;
    char pad[0x9C - 8];
};
typedef UnkVirt_001164D0 T;
extern "C" void SQVM_Construct(T* p, s32 a);
struct Ref {
    u32 flags; T* p;
    Ref(T* x) : p(x) { flags = 0x8001000; if (flags & 0x8000000) p->ref++; }
    ~Ref() { if (flags & 0x8000000) { if (--p->ref == 0) p->v1(); } }
};
struct O { u8 p0[0x80]; s32 u80; };
extern "C" s32 func_0014E200(T* p, O* o, s32 a);
extern "C" void SQVM_Push(O* o, Ref* r);
extern "C" T* sq_newthread(O* o, s32 a) {
    s32 v = o->u80;
    T* p = (T*)func_0013EAD0(0x9C);
    if (p) SQVM_Construct(p, v);
    if (func_0014E200(p, o, a)) {
        Ref r(p);
        SQVM_Push(o, &r);
        return p;
    }
    p->~T();
    __dla__FPv_thunk(p, 0x9C);
    return 0;
}
/* sq_newthread was func_001164D0 (address 0x001164D0); evidence: analysis/naming/names.csv */
