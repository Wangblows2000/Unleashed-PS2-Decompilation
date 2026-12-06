#include "common.h"
class CVector_ENM_DAY;
extern "C" void func_00517E30(CVector_ENM_DAY* v, const void* p);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const void* p) { func_00517E30(this, p); }
    virtual ~CVector_ENM_DAY() {}
};
struct M8F0D90 { f32 m[16]; };
struct Q8F0D90 { f32 v[4]; };
struct TE8F0D90 { void* w0; void* w4; void* w8; void* wC; };
struct S8F0D90 {
    u8 pad0[0x99C];
    u8 unk99C[0xC];
    u8 unk9A8[0x2C];
    s32 unk9D4;
    u8 pad9D8[0x9E0 - 0x9D8];
    f32 unk9E0;
    f32 unk9E4;
    f32 unk9E8;
    f32 unk9EC;
    f32 unk9F0;
    f32 unk9F4;
    f32 unk9F8;
    u8 pad9FC[0xA94 - 0x9FC];
    void* unkA94;
    u8 padA98[0xAE0 - 0xA98];
    CVector_ENM_DAY unkAE0;
    CVector_ENM_DAY unkAF0;
    u8 padB00[0xBF0 - 0xB00];
    u8 unkBF0[4];
};
extern "C" {
extern TE8F0D90 D_0093FB80[];
extern void* D_0093FA68[];
extern void* D_0093FA48[];
extern void* D_0093FA58[];
extern u8 D_007C2DE0[];
extern u8 D_0093BD18[];
CVector_ENM_DAY func_008E2590(CVector_ENM_DAY* a, const void* b);
void func_001FA490(M8F0D90* d, const void* s);
void func_001F9F50(M8F0D90* m, s32 a);
CVector_ENM_DAY func_001F9C80(const M8F0D90& m);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* v, const CVector_ENM_DAY& r);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& r);
void* func_001F8060(S8F0D90* s);
void func_001F7560(void* p, M8F0D90* m);
Q8F0D90 func_00516E40(const void* p);
void func_00278400(S8F0D90* o, S8F0D90* p, const CVector_ENM_DAY& v, const Q8F0D90& q, f32 f);
void func_001F7BD0(S8F0D90* s, s32 a, s32 b);
void func_000D2990(void* p, S8F0D90* s, s32 a, void* b, s32 c);
}
extern "C" void func_008F0D90(S8F0D90* s) {
    func_008E2590(&s->unkAF0, s->unk99C);
    if (D_0093FB80[s->unk9D4].w8 == D_0093FA68[0]) {
        M8F0D90 m;
        func_001FA490(&m, D_007C2DE0);
        func_001F9F50(&m, (s32)(182.044449f * s->unk9F4));
        func_008CF260(&s->unkAE0, func_001F9C80(m));
        func_001F94D0(&s->unkAE0, s->unk9F8);
        func_001F92E0(&s->unkAE0, CVector_ENM_DAY(s->unk99C));
    if (D_0093FB80[s->unk9D4].wC == D_0093FA48[0]) {
        M8F0D90 m;
        func_001FA490(&m, D_007C2DE0);
        func_001F9F50(&m, (s32)(182.044449f * s->unk9EC));
        func_008CF260(&s->unkAF0, func_001F9C80(m));
        func_001F94D0(&s->unkAF0, s->unk9F0);
        func_001F92E0(&s->unkAF0, s->unkAE0);
    } else {
        func_008CF260(&s->unkAF0, s->unkAE0);
    }
    }
    void* k = D_0093FA48[0];
    if (D_0093FB80[s->unk9D4].w8 == k) {
        M8F0D90 m;
        func_001FA490(&m, D_007C2DE0);
        func_001F7560(func_001F8060(s), &m);
        func_001F9F50(&m, (s32)(182.044449f * s->unk9EC));
        func_008CF260(&s->unkAF0, func_001F9C80(m));
        func_001F94D0(&s->unkAF0, s->unk9F0);
        func_001F92E0(&s->unkAF0, CVector_ENM_DAY(s->unk99C));
    }
    if (D_0093FB80[s->unk9D4].w8 == D_0093FA58[0] && D_0093FB80[s->unk9D4].wC == k) {
        M8F0D90 m;
        func_001FA490(&m, D_007C2DE0);
        func_001F9F50(&m, (s32)(182.044449f * s->unk9EC));
        func_008CF260(&s->unkAF0, func_001F9C80(m));
        func_001F94D0(&s->unkAF0, s->unk9F0);
        func_001F92E0(&s->unkAF0, CVector_ENM_DAY(s->unk99C));
    }
    if (s->unk9E8 == 0.0f || s->unk9E8 == 3.0f) s->unk9E8 = 30.0f;
    if (s->unk9E4 == 0.0f) s->unk9E4 = 360.0f;
    func_00278400(s, s, CVector_ENM_DAY(s->unk99C), func_00516E40(s->unk9A8), s->unk9E0);
    func_001F7BD0(s, 2, 0x10003E8);
    s->unkA94 = D_0093FB80[s->unk9D4].w0;
    func_000D2990(s->unkBF0, s, 4, D_0093BD18, 0);
}
