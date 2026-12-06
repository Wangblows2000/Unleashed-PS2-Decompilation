// near miss: 18/31, only FPU register pair swapped ($f0/$f1) in the final division
#include "common.h"
extern "C" s32 D_0087C330[];
class UnkVirt_000D91A0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(f32 r);
};
extern "C" void func_000D91A0(UnkVirt_000D91A0* o, s32 fps) {
    if (fps == 30) {
        D_0087C330[1] = D_0087C330[0] / 2;
    } else if (fps == 60) {
        D_0087C330[1] = D_0087C330[0];
    }
    o->v11(60.0f / (f32)D_0087C330[1]);
}
