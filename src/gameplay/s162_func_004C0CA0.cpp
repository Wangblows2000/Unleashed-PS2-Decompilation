#include "common.h"
class UnkVirt_004C0CA0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual int v3(); virtual void v4(); virtual void v5(); virtual void v6();
    struct F { char pad[0xD0]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; }* p4;
};
extern "C" s32 D_008709A4;
extern "C" char D_0087F7B0[];
extern "C" int func_004C0FF0(void* p);
extern "C" void* func_00364F90();
extern "C" u16 func_0036ABB0(void* p);
extern "C" void* func_0010CF00(u16 id);
extern "C" void func_0010D8D0(void* p, void* a);
extern "C" void func_0036B440(void* p);
extern "C" void func_00365180(void* p);
extern "C" void func_0036F790(void* p, int a);
extern "C" void func_000D93D0(void* p);
extern "C" void func_000D0780();
extern "C" int func_000D06B0(int a);
extern "C" void func_000D0520();
extern "C" void func_000D9250(void* p, int a);
extern "C" int func_004C0CA0(UnkVirt_004C0CA0* self) {
    int r = 0;
    self->v6();
    for (u32 n = D_008709A4; (bool)n && r == 0; n--) {
        if (D_008709A4) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_004C0FF0(self);
        }
        if (self->p4->b0) {
            if (self->p4->b2) {
                int id = func_0036ABB0(func_00364F90());
                if (id != 0x6D) {
                    func_0010D8D0(D_0087F7B0, func_0010CF00(id));
                } else {
                    func_0036B440(func_00364F90());
                    func_00365180(func_00364F90());
                    func_0036F790(func_00364F90(), 0);
                    r = 2;
                }
            }
            if (self->p4->b1) {
                func_0036B440(func_00364F90());
                func_00365180(func_00364F90());
                func_0036F790(func_00364F90(), 0);
                r = 2;
            }
        }
        func_000D93D0(self);
    }
    self->v4();
    func_000D0780();
    if (func_000D06B0(0) && r == 0) {
        r = 3;
        func_000D0520();
        func_000D9250(self, 0xC);
    }
    return r;
}
