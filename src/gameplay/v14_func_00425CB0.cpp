#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void func_001FA490(void* d, const void* s);
struct M {
    char b[0x40];
    M(const M& o) { func_001FA490(this, &o); }
};
struct Q4 { f32 v[4]; };
class UnkVirt_00425CB0 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual f32 v1();
    char pad2[0x19C - 0x20];
    s32 f19C;
};
extern s32 D_0087367C;
extern "C" {
void* func_001090D0(UnkVirt_00425CB0* s, int i);
void* func_00109540(UnkVirt_00425CB0* s, int i);
void* func_00109970(UnkVirt_00425CB0* s, int i);
void func_002152F0(void* o, const M* m);
void func_001FE260(void* o, const M* m);
C_0084A2C0 func_00425110(s32 a, s32 b);
C_0084A2C0 func_004251A0(s32 a, s32 b);
C_0084A2C0 func_00425230(s32 a, s32 b);
void func_001FA0B0(M* m, const C_0084A2C0& v);
C_0084A2C0 func_001F9D00(const M& m);
Q4 func_001F8B90(const M& m);
void func_00212DD0(void* o, const C_0084A2C0& v);
void func_00211690(void* o, const Q4& q);
void func_002119A0(void* o, const char* s);
void func_0020F470(void* o, f32 f);
}
extern "C" char D_007C2DD0[];
extern "C" void func_00425CB0(UnkVirt_00425CB0* self, const M* p) {
    switch (self->f19C) {
    default:
        func_002152F0(func_001090D0(self, 0), p);
        func_001FE260(func_00109540(self, 0), p);
        break;
    case 3:
    case 4:
    case 5: {
        M m(*p);
        func_001FA0B0(&m, func_00425110(D_0087367C, self->f19C));
        func_002152F0(func_001090D0(self, 0), &m);
        func_001FE260(func_00109540(self, 0), p);
        break;
    }
    case 1:
    case 2:
    case 7: {
        M m1(*p);
        M m2(*p);
        func_001FA0B0(&m1, func_00425110(D_0087367C, self->f19C));
        func_001FA0B0(&m2, func_004251A0(D_0087367C, self->f19C));
        func_002152F0(func_001090D0(self, 0), &m1);
        func_001FE260(func_00109540(self, 0), &m2);
        M m3(*p);
        func_001FA0B0(&m3, func_00425230(D_0087367C, self->f19C));
        func_001FE260(func_00109540(self, 1), &m3);
        break;
    }
    case 16: {
        M a(*p);
        M b(*p);
        func_001FA0B0(&a, func_00425110(D_0087367C, self->f19C));
        func_001FA0B0(&b, func_004251A0(D_0087367C, self->f19C));
        func_00212DD0(func_00109970(self, 0), func_001F9D00(a));
        void* o = func_00109970(self, 0);
        func_00211690(o, func_001F8B90(a));
        func_002119A0(func_00109970(self, 0), D_007C2DD0);
        void* o2 = func_00109970(self, 0);
        func_0020F470(o2, self->v1());
        func_001FE260(func_00109540(self, 0), &b);
        break;
    }
    }
}
