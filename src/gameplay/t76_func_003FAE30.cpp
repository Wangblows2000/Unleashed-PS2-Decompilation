#include "common.h"
class UnkVirt_003FAE30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
};
struct S { UnkVirt_003FAE30* obj; };
extern "C" s32 D_008709A4;
extern "C" s32 MovieScript_Update_ThreeStaticsThenCheckGe2(S*);
extern "C" s32 func_003FB090(S*);
extern "C" void func_000D93D0(UnkVirt_003FAE30*);
extern "C" void func_003FB190(S*);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520();
extern "C" void func_000D9250(UnkVirt_003FAE30*, s32);
static inline bool nz(s32 x) { return x != 0; }
extern "C" s32 func_003FAE30(S* self) {
    s32 r = 0;
    s32 n;
    self->obj->v6();
    n = D_008709A4;
    while (!((s32)(n != 0) ^ 1) && r == 0) {
        if (D_008709A4 != 0) {
            r = MovieScript_Update_ThreeStaticsThenCheckGe2(self);
            D_008709A4--;
        } else {
            r = func_003FB090(self);
        }
        func_000D93D0(self->obj);
        n--;
    }
    func_003FB190(self);
    func_000D0780();
    if (func_000D06B0(0) != 0 && r == 0) {
        r = 3;
        func_000D0520();
        func_000D9250(self->obj, 0xC);
    }
    return r;
}
