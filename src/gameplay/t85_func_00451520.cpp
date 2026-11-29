#include "common.h"
// Update loop (TENTATIVE): runs up to D_008709A4 steps; each step uses virtual slot 3 while D_008709A4 is
// nonzero (decrementing it) or func_004517B0, then checks func_00451E60(this->+4).
extern "C" s32 D_008709A4;
class UnkVirt_00451520 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    void* p4;
};
extern "C" s32 func_004517B0(UnkVirt_00451520* s);
extern "C" s32 func_00451E60(void* p);
extern "C" char* func_0040E580(void);
extern "C" void func_000D9250(void* s, s32 n);
extern "C" void func_000D93D0(void* s);
extern "C" void func_000D0780(void);
extern "C" s32 func_000D06B0(s32 n);
extern "C" void func_000D0520(void);
inline s32 fail(UnkVirt_00451520* self) {
    *(s32*)(func_0040E580() + 4) = 9;
    func_000D9250(self, 0x14);
    return 2;
}
extern "C" s32 func_00451520(UnkVirt_00451520* self) {
    s32 r = 0;
    self->v6();
    s32 i = D_008709A4;
    while (!!i && r == 0) {
        if (D_008709A4 != 0) {
            r = self->v3();
            D_008709A4--;
        } else {
            r = func_004517B0(self);
        }
        if (func_00451E60(self->p4)) {
            char* q = func_0040E580();
            *(s32*)(q + 4) = 9;
            func_000D9250(self, 0x14);
            r = 2;
        }
        func_000D93D0(self);
        i--;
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
