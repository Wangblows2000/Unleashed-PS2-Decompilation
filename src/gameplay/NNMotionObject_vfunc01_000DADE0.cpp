#include "common.h"
class H2VCallDADE0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    u8 unk4[0x12C];
    void* unk130;
};
extern "C" void func_000DB8B0(H2VCallDADE0* self);
extern "C" void func_000D6700(void* p);
extern "C" void NNMotionObject_vfunc01(H2VCallDADE0* self) {
    func_000DB8B0(self);
    self->v3();
    if (self->unk130 != 0) {
        func_000D6700(self->unk130);
        self->unk130 = 0;
    }
}
/* NNMotionObject_vfunc01 was func_000DADE0 (address 0x000DADE0); evidence: analysis/naming/names.csv */
