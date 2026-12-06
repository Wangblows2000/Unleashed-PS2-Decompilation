#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Q90E3A0 { f32 x, y, z, w; Q90E3A0() {} Q90E3A0(const Q90E3A0&); };
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
class UnkVirt_0090E3A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(void* a);
};
struct O90E3A0 {
    u8 pad0[0xD0];
    UnkVirt_0090E3A0* pD0;
    u8 padD4[0x4D0 - 0xD4];
    u8 v4D0[0x990 - 0x4D0];
    s32 i990;
    void* p994;
    u8 pad998[0x9A0 - 0x998];
    s32 i9A0;
    u8 pad9A4[0x9B4 - 0x9A4];
    s32 i9B4;
    s32 i9B8;
    f32 f9BC;
};
extern "C" {
extern void* D_00872FD0;
void func_0090E700(O90E3A0* o);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
s32 func_00680488();
CVector_ENM_DAY func_001F9D00(const void* m);
Q90E3A0 func_001F8B90(const void* m);
void func_001F88E0(Q90E3A0* q);
void func_00277C60(O90E3A0* o, s32 a, s32 b, s32 c, const CVector_ENM_DAY& d, const CVector_ENM_DAY& e, const Q90E3A0& f, s32 g);
void func_002156D0(void* p, f32 f);
void func_00215630(void* p, s32 a);
void func_00201C80(void* p, s32 a);
void func_002151C0(void* p, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void func_00215510(void* p, const CVector_ENM_DAY& a);
void func_0023AF60(O90E3A0* o, s32 a);
void func_002F72F0(void* p, s32 a, O90E3A0* o);
void func_002F71D0(void* p, s32 a, BB* b);
void CVector_Destruct56(void* p, s32 a);
}
extern "C" void func_0090E3A0(O90E3A0* self, const CVector_ENM_DAY& p, f32 f) {
    if (self->i9A0) {
        func_0090E700(self);
        self->f9BC = f;
        CVector_ENM_DAY a = func_008D0870(p, CVector_ENM_DAY(0.0f, 45.0f, 0.0f));
        a.y += (f32)(func_00680488() % 20);
        CVector_ENM_DAY b = func_001F9D00(self->v4D0);
        Q90E3A0 q = func_001F8B90(self->v4D0);
        func_001F88E0(&q);
        func_00277C60(self, 1, self->i9B4, self->i990, b, CVector_ENM_DAY(1.0f, 1.0f, 1.0f), q, 0);
        func_002156D0(self->pD0, 5.0f);
        func_00215630(self->pD0, 2);
        self->pD0->v3(D_00872FD0);
        func_00201C80(self->pD0, 0x2001);
        func_002151C0(self->pD0, a, b);
        func_00215510(self->pD0, CVector_ENM_DAY(3.0f + (f32)(func_00680488() % 3), 5.0f + (f32)(func_00680488() % 5), 3.0f + (f32)(func_00680488() % 3)));
        func_0023AF60(self, self->i9B8);
        func_002F72F0(self->p994, 0, self);
        BB* bb = (BB*)(SS*)self;
        func_002F71D0(self->p994, 1, bb);
        if (self->p994) {
            CVector_Destruct56(self->p994, 1);
            self->p994 = 0;
        }
        self->i9A0 = 0;
    }
}
