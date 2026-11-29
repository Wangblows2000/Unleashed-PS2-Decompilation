#include "common.h"
class UnkVirt_004D55E0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32 f);
};
extern "C" void func_004D55E0(u8* self, f32 f) {
    if (*(u32*)(self + 0x464) & 2) {
        if (*(s32*)(self + 0x450) == 2) {
            ((UnkVirt_004D55E0*)(self + 0x1F0))->v11(f * *(f32*)(self + 0x4BC));
        } else {
            ((UnkVirt_004D55E0*)(self + 0xB0))->v11(f * *(f32*)(self + 0x4BC));
        }
    }
}
