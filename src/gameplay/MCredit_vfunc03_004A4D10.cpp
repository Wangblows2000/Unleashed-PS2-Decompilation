#include "common.h"
struct O { char p0[4]; int f04; char p08[8]; f32 f10, f14, f18; int f1c; f32 f20; int f24, f28, f2c, f30; char tail[0x10]; };
class UnkVirt_004A4D10 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct W { char p[0x24]; int cnt; };
extern "C" f32 D_008709A8;
extern "C" int D_00872C0C;
extern "C" int func_000E5A40(void*);
extern "C" void func_000E1A70(int, f32);
extern "C" int func_004A4A10();
extern "C" void func_0023BC90(int);
extern "C" int func_000E62E0(int, int);
extern "C" void func_000E5EE0(O*);
extern "C" void func_000F6A30(int, f32, int, O*, int);
extern "C" void func_000E5E20(O*, int);
extern "C" void func_004A4E30(void*);
extern "C" UnkVirt_004A4D10* func_000E5920();
extern "C" W* func_000E65B0(void*);
extern "C" void func_004A4EC0(void*);
struct T { char p0[4]; int h; char p8[4]; int st; };
extern "C" void MCredit_vfunc03(T* t) {
    func_000E1A70(func_000E5A40(t), D_008709A8);
    func_0023BC90(func_004A4A10());
    if (t->st == 2) {
        int x = func_000E62E0(t->h, 0);
        if (x) {
            O o;
            func_000E5EE0(&o);
            o.f04 = 0;
            o.f28 = 0; o.f2c = 0; o.f30 = 0;
            o.f10 = 0; o.f1c = 0; o.f24 = 0;
            o.f14 = 20.0f; o.f18 = 30.0f; o.f20 = 1.0f;
            func_000F6A30(x, 0.0f, 0, &o, 0);
            func_000E5E20(&o, -1);
        }
    }
    func_004A4E30(t);
    func_000E5920()->v3(D_008709A8);
    func_000E65B0(&D_00872C0C)->cnt++;
    func_004A4EC0(t);
}
/* MCredit_vfunc03 was func_004A4D10 (address 0x004A4D10); evidence: analysis/naming/names.csv */
