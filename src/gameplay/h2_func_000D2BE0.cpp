#include "common.h"
class H2InnerP {
public:
    char pad[0x18];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(void* x);
};
struct H2Obj2BE0 {
    u8 unk0[0x14];
    H2InnerP* unk14;
};
extern "C" void func_000D2BE0(H2Obj2BE0* self) {
    H2InnerP* p = self->unk14;
    if (p != 0) {
        p->v4(self);
        self->unk14 = 0;
    }
}
