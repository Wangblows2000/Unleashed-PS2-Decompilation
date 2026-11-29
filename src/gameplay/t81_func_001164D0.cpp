#include "common.h"
extern "C" {
void* func_0013EAD0(u32 n);
void func_0013EB70(void* p, u32 n);
}
class UnkVirt_001164D0 {
public:
    virtual ~UnkVirt_001164D0();
    virtual void v1();
    s32 ref;
    char pad[0x9C - 8];
};
typedef UnkVirt_001164D0 T;
extern "C" void func_0014C760(T* p, s32 a);
struct Ref {
    u32 flags; T* p;
    Ref(T* x) : p(x) { flags = 0x8001000; if (flags & 0x8000000) p->ref++; }
    ~Ref() { if (flags & 0x8000000) { if (--p->ref == 0) p->v1(); } }
};
struct O { u8 p0[0x80]; s32 u80; };
extern "C" s32 func_0014E200(T* p, O* o, s32 a);
extern "C" void func_001576B0(O* o, Ref* r);
extern "C" T* func_001164D0(O* o, s32 a) {
    s32 v = o->u80;
    T* p = (T*)func_0013EAD0(0x9C);
    if (p) func_0014C760(p, v);
    if (func_0014E200(p, o, a)) {
        Ref r(p);
        func_001576B0(o, &r);
        return p;
    }
    p->~T();
    func_0013EB70(p, 0x9C);
    return 0;
}
