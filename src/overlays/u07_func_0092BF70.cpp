#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_008D36D0(void* t, void* s);
extern "C" void func_008D3660(void* t, s32 f);
struct Name92BF70 {
    u32 unk0, unk4, unk8;
    Name92BF70(void* s, int) { func_008D36D0(this, s); }
    ~Name92BF70() { func_008D3660(this, -1); }
};
struct M92BF70 { u8 b[0x40]; };
struct S92BF70 {
    u8 p0[0x4B0];
    u8 u4B0[0x20];
    u8 u4D0[0x50];
    u8 u520[0x594 - 0x520];
    void* u594;
    void* u598;
    u8 p59C[0xA0C - 0x59C];
    u8 uA0C[0xA8C - 0xA0C];
    s32 uA8C;
    u8 pA90[0xB00 - 0xA90];
    f32 uB00;
};
extern "C" void* const D_009454D8[];
extern "C" void func_000D9530(void* p);
extern "C" void func_001FA490(M92BF70* d, const void* s);
extern "C" void func_001FA090(M92BF70* m, f32 x, f32 y, f32 z);
extern "C" void* func_00164120(void* p);
extern "C" s32 func_008D33A0(Name92BF70* n, void* s);
extern "C" CVector_ENM_DAY func_008D0870(const void* p, const CVector_ENM_DAY& o);
extern "C" void func_001F9D70(M92BF70* m, const CVector_ENM_DAY& v);
extern "C" void func_000D98A0(M92BF70* m, void* a, void* b, u32 c, s32 d, s32 e);
extern "C" void EnmEggShackle_vfunc05_ENM_DAY(S92BF70* s) {
    if (s->uA8C != 0) {
        func_000D9530(s->u4B0);
        M92BF70 m;
        func_001FA490(&m, s->u4D0);
        func_001FA090(&m, s->uB00, s->uB00, s->uB00);
        {
            Name92BF70 n(func_00164120(s->uA0C), 0);
            if (!func_008D33A0(&n, D_009454D8[0])) {
                func_001F9D70(&m, func_008D0870(s->u520, CVector_ENM_DAY(0.0f, 0.2f, 0.0f)));
            }
        }
        func_000D98A0(&m, s->u598, s->u594, 0x80000000, 0, 1);
    }
}
