#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct Mgr { u32 d[4]; };
struct W { u32 d[4]; };
struct B64 { char b[0x40]; };
extern Mgr D_0087C600;
extern W D_00881230;
extern Mgr* D_00873234;
extern s8 D_00872CEC;
struct S { char p0[8]; s32 state; char pC[8]; s32 n14; char p18[0xC]; f32 f24; char p28[0x170]; s32 n198; };
extern "C" void func_0024C570(char* p, int n);
extern "C" void func_0024BF30(char* p, int a, int b);
extern "C" void func_0024ADA0(char* p, int a);
extern "C" void func_004E3970(int a);
extern "C" void func_0024A610(char* p, int a, C_0084A2C0* v);
extern "C" int func_0024C300(char* p);
extern "C" int func_0024C400(char* p);
extern "C" void func_002676B0(S* s, int a, char* p);
extern "C" void func_002AF3C0(Mgr* m);
extern "C" void func_002AF400();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
extern "C" void func_002AFBD0(Mgr* m, int id);
extern "C" void func_002726A0(S* s, char* p);
extern "C" void func_001EF2E0(B64* b, char* p);
extern "C" int func_002AF780(Mgr* m, int a, B64* b, char* p, int z);
static inline Mgr* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00881230);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_002711A0(S* self, char* p) {
    B64 b;
    func_0024C570(p, 1);
    self->f24 += *(f32*)(p + 0x3E0);
    if (self->state == 0 && *(u8*)(p + 0x37C) == 1) {
        func_0024BF30(p, 0x90, 0);
        (*(s32*)(p + 0x2648))++;
        *(s32*)(p + 0x2644) = 1;
        *(char**)(p + 0x2650) = p + 0x26C0;
        *(s16*)(p + 0x26C0) = 0xB;
        *(s16*)(p + 0x26C2) = 0;
        *(s16*)(p + 0x26D2) = 1;
        *(s16*)(p + 0x26C0) = -1;
        self->n14 = 0;
        self->f24 = 0.0f;
        self->n198 = -1;
        func_0024ADA0(p, 0x2306A9);
        func_004E3970(0x12);
        self->state = 1;
    } else if (self->state == 1) {
        f32 t = self->f24 / 0.15f;
        if (t > 1.0f) {
            t = 1.0f;
            self->state = 2;
        }
        *(u8*)(p + 0x2721) = 1;
        C_0084A2C0 v(t, t, t);
        func_0024A610(p, 1, &v);
    } else if (self->state == 2) {
        *(u8*)(p + 0x2721) = 0;
        if (func_0024C300(p) != 0 || func_0024C400(p) != 0x90) {
            func_002676B0(self, 0, p);
            if (self->n198 != -1) func_002AFBD0(inst(), self->n198);
            func_002726A0(self, p);
        }
    }
    if (self->n14 == 0 && self->f24 >= 0.25f) {
        func_001EF2E0(&b, p);
        self->n198 = func_002AF780(inst(), 0x153, &b, p, 0);
        self->n14 = 1;
    }
}
