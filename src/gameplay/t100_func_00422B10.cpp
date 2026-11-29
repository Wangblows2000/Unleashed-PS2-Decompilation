#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 D_008709A4;
class UnkVirt_00422B10 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad4[0x18];
    s32 f1C;
};
extern "C" s32 func_00422E20(UnkVirt_00422B10* self);
extern "C" void func_000D93D0(UnkVirt_00422B10* self);
extern "C" s32 func_004235C0(UnkVirt_00422B10* self);
extern "C" s32 func_00423B00(UnkVirt_00422B10* self);
extern "C" s32 func_00423A40(UnkVirt_00422B10* self);
extern "C" s32 func_00423BC0(UnkVirt_00422B10* self);
extern "C" void func_000D9250(UnkVirt_00422B10* self, s32 n);
extern "C" void func_0010D4E0(void* p, s32 n);
extern "C" void func_0010D4A0(void* p, s32 n);
extern "C" void func_000D0780();
extern "C" s32 func_000D06B0(s32 n);
extern "C" void func_000D0520();
extern "C" s32 func_00422B10(UnkVirt_00422B10* self) {
    s32 r = 0;
    self->v6();
    s32 n = D_008709A4;
    while ((bool)n && r == 0) {
        if (D_008709A4) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_00422E20(self);
        }
        func_000D93D0(self);
        n--;
        if (func_004235C0(self)) {
            if (func_00423B00(self)) {
                func_000D9250(self, 9);
                r = 2;
            }
            if (func_00423A40(self)) {
                func_0010D4E0(D_0087F7B0, 0);
                func_0010D4A0(D_0087F7B0, 0);
                func_000D9250(self, 4);
                r = 2;
            }
            if (func_00423BC0(self)) {
                func_000D9250(self, 1);
                r = 2;
            }
        }
    }
    if (self->f1C >= 0) self->f1C--;
    self->v4();
    func_000D0780();
    if (func_000D06B0(0) && r == 0) {
        r = 3;
        func_000D0520();
        func_000D9250(self, 0xC);
    }
    return r;
}
