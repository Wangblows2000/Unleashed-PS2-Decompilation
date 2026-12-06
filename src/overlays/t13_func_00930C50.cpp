#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
class CO_000FE1A0_000FD0C0 {
public:
    char pad[0x14];
    s32 f14;
    char pad2[0x30 - 0x18];
    CO_000FE1A0_000FD0C0(void* p);
    ~CO_000FE1A0_000FD0C0();
};
struct S {
    char pad0[0x9F8];
    char pad1[0xA04 - 0x9F8];
    f32 fA04;
    f32 fA08;
    s32 iA0C;
    s32 iA10;
    s32 iA14;
    s32 iA18;
    char pad2[0xB00 - 0xA1C];
    char mB00[0xD58 - 0xB00];
    f32 fD58;
    char pad3[0xFD0 - 0xD5C];
    char vFD0[0x10];
    s32 fFE0;
    s32 fFE4;
    s32 fFE8;
    s32 fFEC;
    u8 bFF0;
    char pad4[3];
    f32 fFF4;
    s32 fFF8;
};
struct G { char pad[0x28]; f32 f28; };
extern "C" void* D_008732BC;
extern "C" CVector_ENM_NIGH D_007C2DD0;
extern "C" char D_0097CAC8[];
extern "C" void func_001F7BD0(S* self, s32 a, s32 b);
extern "C" void func_00930480(S* self);
extern "C" void func_009306C0(S* self);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void* func_000FDA10(void* p, s32 n);
extern "C" void func_002EF4A0(void* a, s32 b);
extern "C" void func_00921100(S* self);
extern "C" G* func_002EF490();
extern "C" void func_00278A30(S* self, f32 v);
extern "C" void func_009317F0(S* self, s32 n);
extern "C" CVector_ENM_NIGH func_008D0250(void* p, const CVector_ENM_NIGH& c);
extern "C" f32 func_00922CC0(S* self, f32 a, f32 b);
extern "C" void func_0029BBE0(void* p, s32 n);
extern "C" void func_0029BC90(void* p, s32 n);
extern "C" void func_0029BC70(void* p, s32 n);
extern "C" void func_00931600(S* self, void* p);
static inline void helper() {
    void* o = func_001F7C90(1, 0x25);
    CO_000FE1A0_000FD0C0 a(func_000FDA10(func_000FDA10(o, 4), 0));
    func_002EF4A0(D_008732BC, a.f14);
}
extern "C" void func_00930C50(S* self) {
    func_001F7BD0(self, 2, 0x010003E8);
    func_00930480(self);
    func_009306C0(self);
    helper();
    func_00921100(self);
    func_00278A30(self, func_002EF490()->f28);
    func_009317F0(self, 0);
    func_008D0250(self->vFD0, D_007C2DD0);
    self->fFEC = -1;
    self->fFF4 = 1.0f;
    self->fFF8 = 0;
    self->fFE0 = (s32)func_00922CC0(self, (f32)self->iA0C, (f32)self->iA10);
    self->fD58 = func_00922CC0(self, self->fA04, self->fA08);
    self->fFE4 = 0;
    self->fFE8 = (s32)func_00922CC0(self, (f32)self->iA14, (f32)self->iA18);
    self->bFF0 = 0;
    func_0029BBE0(self->mB00, 1);
    func_0029BC90(self->mB00, 3);
    func_0029BC70(self->mB00, 3);
    func_00931600(self, D_0097CAC8);
}
