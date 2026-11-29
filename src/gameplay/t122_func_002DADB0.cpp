#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
struct M40 { char b[0x40]; };
struct Pair { s32 a; s32 b; };
struct E { s32 m0; s32 m4; f32 m8; s32 mC; C_0084A2C0 m10; f32 m20; f32 m24; f32 m28; char p2C[4]; M40 m30; Pair list[0x10]; };
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    E* operator->() const { return p; }
    It& operator++() { p++; return *this; }
};
struct Self { char p0[0x18]; s32 m18; E* m1C; };
extern "C" {
extern char* D_00872F48;
extern u8 D_00885BB0[][0x40];
C_0084A2C0 func_000DB420(C_0084A2C0* a, const C_0084A2C0& b);
void func_0067EB10(void* d, const void* s, u32 n);
void func_002DB3F0(Self* s);
C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
f32 func_001F93B0(const C_0084A2C0* a);
C_0084A2C0 func_001DA790(const M40& m, const C_0084A2C0& v);
}
extern "C" void func_002DADB0(Self* self) {
    C_0084A2C0 pos;
    func_000DB420(&pos, *(C_0084A2C0*)(D_00872F48 + 0xD0));
    u8 save[0x200];
    func_0067EB10(save, D_00885BB0, 0x200);
    func_002DB3F0(self);
    C_0084A2C0 d;
    C_0084A2C0 l;
    s32 count = 0;
    for (It it(self->m1C); it != It(self->m1C + self->m18); ++it) {
        func_000DB420(&d, func_000ED2F0(pos, it->m10));
        if (func_001F93B0(&d) <= it->m8) {
            func_000DB420(&l, func_001DA790(it->m30, pos));
            if (l.x >= -it->m20 && it->m20 >= l.x && l.y >= -it->m24 && it->m24 >= l.y && l.z >= -it->m28 && it->m28 >= l.z) {
                for (s32 j = 0; j < it->mC; j++) D_00885BB0[it->list[j].a][it->list[j].b] = 1;
                count++;
                D_00885BB0[it->m0][it->m4] = 1;
            }
        }
    }
    if (count <= 0) func_0067EB10(D_00885BB0, save, 0x200);
}
