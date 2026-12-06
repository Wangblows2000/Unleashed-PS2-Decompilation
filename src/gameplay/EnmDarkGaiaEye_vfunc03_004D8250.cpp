#include "common.h"
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct P { f32 a; s32 b; P() : a(0.0f), b(0) {} };
class B {
public:
    char p0[4];
    u16 h4;
    char p6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual s32 v29();
};
class Self : public B {
public:
    char pad20[0xE8 - 0x20];
    void* unkE8;
    char padEC[0x370 - 0xEC];
    char unk370[0x5C0 - 0x370];
    s32 unk5C0;
    char pad5C4[0x5E8 - 0x5C4];
    char unk5E8[0x640 - 0x5E8];
    s32 unk640;
    s32 pad644_;
    char pad648[0x650 - 0x648];
    char unk650[0x6D0 - 0x650];
    char unk6D0[0x6E8 - 0x6D0];
    s32 unk6E8;
};
struct Gl { char pad[0x34]; s32 n34; };
struct S476100 { u8 b0; char pad[7]; void* p8; };
extern u32 D_00804F98[];
extern u32 D_00804FB8[];
extern "C" Gl* D_00872F48;
extern "C" S476100* D_00873264;
extern "C" char D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_008987B0[];
extern "C" s32 func_00164710(void* p);
extern "C" void func_004D8A10(Self* s, u32 a);
extern "C" void func_004D87E0(Self* s);
extern "C" void func_00161D50(void* p, P* q);
extern "C" void func_00279180(Self* s);
extern "C" void func_0020EF40(void* a, void* b, f32 f);
extern "C" void func_002784C0(Self* s);
extern "C" void func_000DBC90(void* a, u32 b, M* m, void* d);
extern "C" void func_0023B040(Self* s, s32 a, M* m);
extern "C" s32 func_00278830(Self* s, s32 a);
extern "C" void func_001ECC90(Gl* g, s32 a);
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_002C2570();
extern "C" void func_002C1FC0(void* a, s32 b, s32 c);
extern "C" void EnmDarkGaiaEye_vfunc03(Self* self, f32 f) {
    if (func_00164710(self->unk5E8)) {
        func_004D8A10(self, D_00804F98[0]);
        func_004D87E0(self);
        self->unk6E8 = 0;
    }
    self->unk640 = (s32)((f32)self->unk640 + f);
    P p;
    p.a = f;
    p.b = self->unk640;
    func_00161D50(self->unk5E8, &p);
    func_00279180(self);
    func_0020EF40(self->unk6D0, self->unk370, f);
    func_002784C0(self);
    M m;
    func_000DBC90(self->unkE8, D_00804FB8[self->unk5C0], &m, self->unk650);
    func_0023B040(self, self->pad644_, &m);
    if (func_00278830(self, 1) && self->v29()) {
        self->h4 |= 1;
        if (self->unk5C0 == 2) {
            Gl* g = D_00872F48;
            g->n34 = 1;
            func_001ECC90(g, 0);
            if (D_00873264 == 0) {
                if (D_00872C2C == 0) {
                    func_002C2510(D_00874A00);
                    func_00539F80(D_00874A00, func_002C2570, D_008987B0);
                    D_00872C2C = 1;
                }
                D_00873264 = (S476100*)D_00874A00;
            }
            func_002C1FC0(D_00873264->p8, 5, 0);
        }
    }
}
/* EnmDarkGaiaEye_vfunc03 was func_004D8250 (address 0x004D8250); evidence: analysis/naming/names.csv */
