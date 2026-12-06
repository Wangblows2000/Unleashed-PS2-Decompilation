#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M937A40 { f32 m[16]; };
struct Q937A40 { f32 x, y, z, w; };
struct O937A40 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x50];
    u8 unk520[0x10];
    Q937A40 unk530;
    u8 pad540[0x5E0 - 0x540];
    u8 unk5E0[0x40];
    u8 pad620[0x668 - 0x620];
    s32 unk668;
    u8 pad66C[0x6A0 - 0x66C];
    CVector_ENM_DAY unk6A0;
    CVector_ENM_DAY unk6B0;
    u8 pad6C0[0x6D4 - 0x6C0];
    u32 unk6D4;
    f32 unk6D8;
};
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void* out, const void* in);
extern "C" M937A40 func_001FA500(void* a, void* b);
extern "C" CVector_ENM_DAY func_001F9C80(void* m);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" CVector_ENM_DAY func_001F93C0(void* a);
extern "C" void func_001F94D0(void* a, f32 f);
extern "C" CVector_ENM_DAY func_001F9D00(void* m);
extern "C" CVector_ENM_DAY func_008CF250(void* a, f32 f);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" Q937A40 func_001F8B90(void* m);
extern "C" void func_00937A40(O937A40* self, void* mat, void* src) {
    if (self->unk668) {
        if (src != D_007C2DE0) {
            func_001FA490(self->unk5E0, src);
        }
        func_001FA490(self->unk4D0, &func_001FA500(mat, self->unk5E0));
        func_008CF260(&self->unk6B0, func_001F9C80(mat));
        func_008CF260(&self->unk6A0, self->unk6B0);
        func_008CF260(&self->unk6A0, func_001F93C0(&self->unk6A0));
        func_001F94D0(&self->unk6A0, self->unk6D8);
        func_008CF260(self->unk520, func_008D0870(func_001F9D00(self->unk4D0), func_008CF250(&self->unk6A0, (f32)self->unk6D4)));
        self->unk530 = func_001F8B90(self->unk4D0);
    }
}
