#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A67B8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_002AFA30(void* m, s32 id, void* mat);
void func_002AFBD0(void* m, s32 id);
void func_001FA490(void* d, const void* s);
void func_001FA0D0(void* m, f32 x, f32 y, f32 z);
void func_001FA090(void* m, f32 x, f32 y, f32 z);
void func_002F39E0(void* p, void* m);
f32 func_001F7E20();
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A67B8);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct M { u8 b[0x40]; };
extern "C" CVector_MORAY func_001F9D00(const M&);
struct S {
    u8 p0[4]; u16 u4;
    u8 p6[0xC0 - 0x6]; M uC0;
    u8 p100[0x20C - 0x100]; s32 u20C; s32 u210;
    u8 p214[0x254 - 0x214]; u8 u254; u8 p255[3]; s32 u258; void* u25C;
};
extern "C" void func_00996D10(S* s);
extern "C" void func_00996BB0(S* s);
extern "C" void func_00996550(S* s) {
    if (s->u4 & 1) return;
    func_00996D10(s);
    M m;
    func_001FA490(&m, &s->uC0);
    func_001FA0D0(&m, 0.0f, 2.0f, 0.0f);
    func_001FA090(&m, 0.5f, 0.5f, 0.5f);
    func_002AFA30(Mgr2(), s->u210, &m);
    if (s->u20C <= 0) func_00996BB0(s);
    if (func_001F9D00(s->uC0).y <= -10.0f) {
        func_002AFBD0(Mgr2(), s->u210);
        s->u210 = -1;
        s->u4 |= 1;
    }
    if (s->u254 == 1) {
        if (s->u258 <= 0) s->u4 |= 1;
        else s->u258--;
    }
    func_002F39E0(s->u25C, &s->uC0);
    s->u20C = (s32)((f32)s->u20C - func_001F7E20());
}
