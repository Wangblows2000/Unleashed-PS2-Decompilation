#include "common.h"
class UnkRef_00936650 {
public:
    virtual ~UnkRef_00936650();
    u16 mem;
    s16 ref;
    void removeReference() {
        if (mem != 0) {
            if (--ref == 0) delete this;
        }
    }
};
static inline void release(UnkRef_00936650*& o) {
    if (o) {
        o->removeReference();
        o = 0;
    }
}
struct S {
    char pad[0x228];
    UnkRef_00936650* a;
    UnkRef_00936650* b;
    UnkRef_00936650* c;
};
extern "C" void func_00109270(S* p);
extern "C" void func_00108F90(S* p);
extern "C" void func_00936650(S* p) {
    func_00109270(p);
    func_00108F90(p);
    release(p->a);
    release(p->b);
    release(p->c);
}
