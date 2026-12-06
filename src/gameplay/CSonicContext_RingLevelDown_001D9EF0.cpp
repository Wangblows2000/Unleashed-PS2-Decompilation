#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 w0; char c[4]; char* p;
    CO_000DCC90_000D2760(char* s);
    ~CO_000DCC90_000D2760();
};
class E {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void s35(const CO_000DCC90_000D2760& s); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual u32 s55();
    char pad[0x110]; void* p114; char q118[0xCD8]; s32 mDF0; char qDF4[8]; f32 mDFC; char qE00[4]; s32 mE04; u32 mE08;
};
extern "C" {
s32 func_00167510(void* a, s32* b, f32* c, s32 d);
f32 func_00167660(s32 a);
u32 func_001E98B0(s32 a);
void* func_001ED970(void* p);
void CsdDisp_HandleEvent(void* p, char* a, char* b);
void func_001DA140(E* e, u32 n);
}
extern u32 D_00872F3C;
extern f32 D_00872F28;
extern void* D_00872F48;
extern char D_007BDD38[]; extern char D_007BDD50[]; extern char D_007BDD60[];
static inline u32 iparam(E* e, s32 id) {
    s32 a;
    f32 b;
    if (func_00167510(e->p114, &a, &b, id)) return (u32)(b * (f32)func_001E98B0(a));
    return D_00872F3C;
}
static inline f32 fparam(E* e, s32 id) {
    s32 a;
    f32 b;
    if (func_00167510(e->p114, &a, &b, id)) return b * func_00167660(a);
    return D_00872F28;
}
extern "C" void CSonicContext_RingLevelDown(E* self) {
    if (iparam(self, 0x135) < self->mE08) {
        self->mE08--;
        f32 cur = self->mDFC;
        if (cur > fparam(self, 0x134) * (f32)self->mE08) self->mDFC = fparam(self, 0x134) * (f32)self->mE08;
        CsdDisp_HandleEvent(func_001ED970(D_00872F48), D_007BDD38, D_007BDD50);
    }
    self->mE04 = 0;
    u32 k = self->s55();
    func_001DA140(self, (k >= 10) ? 10 : k);
    self->mDF0 -= k;
    self->vf48();
    self->s35(CO_000DCC90_000D2760(D_007BDD60));
}
/* CSonicContext_RingLevelDown was func_001D9EF0 (address 0x001D9EF0); evidence: analysis/naming/names.csv */
