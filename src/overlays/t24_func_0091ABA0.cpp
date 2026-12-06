#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M0091ABA0 { f32 m[16]; };
struct Q0091ABA0 { f32 x, y, z, w; };
struct O0091ABA0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x50];
    u8 unk520[0x10];
    Q0091ABA0 unk530;
    u8 pad540[0x590 - 0x540];
    u8 unk590[0x40];
    u8 padA[0x61C - 0x590 - 0x40];
    s32 unk61C;
    u8 padB[0x660 - 0x61C - 4];
    CVector_ENM_DAY unk660;
    CVector_ENM_DAY unk670;
    u8 pad680[0x694 - 0x680];
    u32 unk694;
    f32 unk698;
};
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void* out, const void* in);
extern "C" M0091ABA0 func_001FA500(void* a, void* b);
extern "C" CVector_ENM_DAY func_001F9C50(void* m, s32 n);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F93C0(void* a);
extern "C" void func_001F94D0(void* a, f32 f);
extern "C" CVector_ENM_DAY func_001F9D00(void* m);
extern "C" CVector_ENM_DAY func_008CF250(void* a, f32 f);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" Q0091ABA0 func_001F8B90(void* m);
extern "C" void func_0091ABA0(O0091ABA0* self, void* mat, void* src) {
    if (self->unk61C) {
        if (src != D_007C2DE0) {
            func_001FA490(self->unk590, src);
        }
        func_001FA490(self->unk4D0, &func_001FA500(mat, self->unk590));
        func_008CF260(&self->unk670, func_001F9C50(self->unk4D0, 1));
        func_008CF260(&self->unk660, self->unk670);
        func_008CF260(&self->unk660, func_001F93C0(&self->unk660));
        func_001F94D0(&self->unk660, self->unk698);
        func_008CF260(self->unk520, func_008D0870(func_001F9D00(self->unk4D0), func_008CF250(&self->unk660, (f32)self->unk694)));
        self->unk530 = func_001F8B90(self->unk4D0);
    }
}
