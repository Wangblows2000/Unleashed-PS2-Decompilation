#include "common.h"
struct M { f32 m[16]; M() {} M(const M& o); };
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948C20[];
extern u8 D_007C2DE0[];
extern u32 D_009460F8[];
extern u32 D_00946118[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_001FA490(M* d, const void* s);
s32 func_0039CCA0(void* p, u32 n);
void func_0039CCB0(void* p, s32 h, M* m, s32 f);
void* func_000D6BD0(unsigned int n);
void func_00937BE0(void* p, void* a);
M func_001FA500(void* a, M* b);
void func_001FA090(M* d, f32 x, f32 y, f32 z);
void func_002AF780(void* m, s32 id, M* mat, s32 a, s32 b);
}
struct CC_00936AF0 {
    u8 pad[0x620];
    s32 unk620;
    u8 pad624[0x664 - 0x624];
    s32 unk664;
    u8 pad668[0xA60 - 0x668];
    s32 unkA60;
    u8 padA64[0xA70 - 0xA64];
    CC_00936AF0(M* m, void* p, bool f);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948C20);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct O9325D0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x594 - 0x4D0];
    void* unk594;
    u8 pad598[0xA94 - 0x598];
    s32 unkA94;
    u8 padA98[0xAD0 - 0xA98];
    CC_00936AF0* unkAD0[2];
};
extern "C" void func_009325D0(O9325D0* self, s32 a, void* b, s32 c) {
    u32 names[2];
    {
        u8* p = (u8*)names;
        u32 n = 8;
        if (p) {
            do {
                *p++ = 0;
            } while (--n);
        }
    }
    names[0] = D_009460F8[0];
    names[1] = D_00946118[0];
    for (u32 i = 0; i < 2; i++) {
        if (self->unkAD0[i] == 0) {
            M m;
            func_001FA490(&m, D_007C2DE0);
            s32 h = func_0039CCA0(self->unk594, names[i]);
            func_0039CCB0(self->unk594, h, &m, 0);
            bool odd = ((i + 1) & 1) != 0;
            self->unkAD0[i] = new CC_00936AF0(&m, self->unk4D0, odd);
            self->unkAD0[i]->unk620 = h;
            func_00937BE0(self->unkAD0[i], b);
            self->unkAD0[i]->unk664 = a;
            self->unkAD0[i]->unkA60 = c;
            if (a == 0) {
                M w = func_001FA500(self->unk4D0, &m);
                func_001FA090(&w, 2.0f, 2.0f, 2.0f);
                func_002AF780(GetMgr2(), 0x61, &w, 0, 1);
            }
        }
    }
    self->unkA94 = 1;
}
