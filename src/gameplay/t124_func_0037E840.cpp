#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; } __attribute__((aligned(16)));
struct Hit {
    u8 hit; char pad[0xF];
    C_0084A2C0 p; C_0084A2C0 n; f32 t; char pad2[0xC];
    Hit() : hit(0), p(0.0f, 1.0f, 0.0f), n(0.0f, 0.0f, 0.0f) {}
};
class OB {
public:
    char pad0[0x1C];
    virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();
    virtual void* v24();
};
class O : public OB {
public:
    char pad20[0x520 - 0x20]; char m520[0x10];
    char pad530[0xA18 - 0x530]; s32 fA18; char padA1C[0xA2C - 0xA1C]; s32 fA2C;
    char padA30[0xA80 - 0xA30]; char mA80[0x10];
    char padA90[0xD88 - 0xA90]; void* fD88;
    char padD8C[0xE00 - 0xD8C]; void* fE00;
};
extern "C" {
C_0084A2C0 func_000DB420(void*, void*);
void func_00212DD0(void*, C_0084A2C0*);
void func_002119A0(void*, void*);
f32 func_001EC4E0(f32);
void func_0020F470(void*, f32);
C_0084A2C0 func_00212E20(void*);
C_0084A2C0 func_0016FF70(C_0084A2C0*);
void func_00211A00(void*, Hit*, C_0084A2C0*, s32, f32);
f32 func_001F96E0(C_0084A2C0*, void*);
void func_001F9A70(void*, void*, C_0084A2C0*);
void func_001F94D0(void*, f32);
void func_001FA490(M*, void*);
s32 func_00405D70(void*);
C_0084A2C0 func_0016F6D0(void*, f32);
void func_001F92E0(C_0084A2C0*, C_0084A2C0*);
void func_00278B40(O*, C_0084A2C0*);
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void (*)(), void*);
s32 func_002AF780(void*, int, void*, void*, int);
extern char D_0087C600[];
extern char D_00890CC0[];
extern void* D_00873234;
extern s8 D_00872CEC;
extern f32 D_008709B4;
}
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890CC0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0037E840(O* self, f32 arg) {
    if (!self->fD88) return;
    C_0084A2C0 a;
    C_0084A2C0 b;
    func_000DB420(&a, self->m520);
    func_00212DD0(self->fD88, &a);
    func_002119A0(self->fD88, self->mA80);
    func_0020F470(self->fD88, func_001EC4E0(arg));
    func_000DB420(&b, &func_00212E20(self->fD88));
    Hit h;
    func_00211A00(self->fD88, &h, &func_0016FF70(&C_0084A2C0(0.0f, 1.0f, 0.0f)), 1, D_008709B4);
    if (h.hit) {
        f32 d = func_001F96E0(&h.p, self->mA80);
        if (d < 0.0f) {
            func_001F9A70(self->mA80, self->mA80, &h.p);
            if (!self->fA2C) func_001F94D0(self->mA80, 0.2f);
            if (!self->fA18 && d < -4.0f) {
                M m;
                func_001FA490(&m, self->v24());
                void* e = self->fE00;
                func_002AF780(getS(), func_00405D70(e), &m, 0, 1);
            }
            self->fA18 = 1;
            func_001F92E0(&b, &func_0016F6D0(self->mA80, D_008709B4));
        }
    } else {
        self->fA18 = 0;
    }
    func_00278B40(self, &b);
}
