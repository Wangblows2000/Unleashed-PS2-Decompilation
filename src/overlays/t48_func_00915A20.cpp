#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY();
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
struct M4 {
    u8 b[0x40];
    M4() {}
    M4(const M4& o);
    M4& operator=(const M4& o);
};
extern "C" void func_001FA490(M4* d, const M4* s);
inline M4::M4(const M4& o) { func_001FA490(this, &o); }
inline M4& M4::operator=(const M4& o) { func_001FA490(this, &o); return *this; }
struct O915A20 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x594 - 0x4D0];
    void* unk594;
    u8 pad598[0xA18 - 0x598];
    s8 unkA18;
    u8 padA19[0xB00 - 0xA19];
    u8 unkB00[0xBC0 - 0xB00];
    char* unkBC0[4];
    u8 padBD0[0xBE4 - 0xBD0];
    s32 unkBE4[4];
    u8 padBF4[0xC00 - 0xBF4];
    M4 unkC00[4];
};
extern "C" u8 D_00943EE8[];
extern "C" u8 D_00943EF8[];
extern "C" u8 D_00948170[];
extern "C" u8 D_009488D0[];
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" s32 func_002AF780(void* p, s32 id, M4* m, s32 a, s32 b);
extern "C" s32 func_0039CCA0(void* p, void* name);
extern "C" void func_0039CCB0(void* p, s32 id, M4* m, s32 a);
extern "C" CVector_ENM_DAY func_001F9D00(const M4* m);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& a, f32 f);
extern "C" void func_001F9D70(M4* m, const CVector_ENM_DAY* v);
extern "C" void* func_000D6BD0(s32 n);
extern "C" char* EnmAirChaserMissile_Construct_ENM_DAY(void* self, const void* m, const void* m2, const void* v, s32 n, f32 f);
extern "C" void func_0091AD40(char* p, s32 a);
extern "C" void func_001FA090(M4* m, f32 x, f32 y, f32 z);
extern "C" void func_001FA0D0(M4* m, f32 x, f32 y, f32 z);
extern "C" M4 func_001FA500(void* a, const M4* b);
extern "C" CVector_ENM_DAY func_001F9CF0(const M4* m);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
inline void* GetEff() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, func_002AF400, D_009488D0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" CVector_ENM_DAY func_00915A20(O915A20* self, s32 flag, s32 a, s32 b) {
    CVector_ENM_DAY pos;
    for (s32 i = 0; i < 4; i++) {
        if (!self->unkBC0[i]) {
            s32 id = func_0039CCA0(self->unk594, flag ? D_00943EE8 : D_00943EF8);
            M4 m;
            func_0039CCB0(self->unk594, id, &m, 0);
            func_001F9D70(&m, &func_008CF250(func_001F9D00(&m), 2.0f));
            void* p = func_000D6BD0(0xFD0);
            if (p) {
                p = EnmAirChaserMissile_Construct_ENM_DAY(p, &m, self->unk4D0, self->unkB00, flag, 2.0f);
            }
            self->unkBC0[i] = (char*)p;
            *(s32*)((char*)p + 0x5D0) = id;
            func_0091AD40(self->unkBC0[i], a);
            *(s32*)(self->unkBC0[i] + 0x618) = b;
            if (!b) {
                func_001FA090(&m, 2.0f, 2.0f, 2.0f);
                func_001FA0D0(&m, 0.0f, 1.3f, 0.0f);
                M4* d = &self->unkC00[i];
                *d = m;
                M4 w = func_001FA500(self->unk4D0, d);
                func_008CF260(pos, func_001F9CF0(&w));
                func_001FA090(&w, 3.0f, 3.0f, 3.0f);
                self->unkBE4[i] = func_002AF780(GetEff(), 0x61, &w, 0, 1);
                self->unkA18++;
            }
            break;
        }
    }
    return pos;
}
