#include "common.h"
struct L {
    s32 a0, a4, a8;
    f32 fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44;
    s32 w48[10];
    u16 h70, h72;
    s32 p74, p78;
    s32 w7C;
    f32 f80;
};
extern "C" {
extern L D_0089C190[8];
extern f32 D_0089C688[];
extern f32 D_0089C68C[];
extern f32 D_0089C690[];
extern f32 D_0089C694[];
extern char D_00816B60[];
void func_0051F5D0(s32 i, f32 a);
void func_0051F420(s32 i, f32 a, f32 b, f32 c);
void func_0051F590(s32 i, f32 a, f32 b, f32 c);
void func_0051F480(s32 i, f32 a, f32 b, f32 c);
void func_0051F3F0(s32 i, s32 n);
void func_00536370(f32 a, f32 b, f32 c, f32 d);
void func_005202F0(void);
void func_00536840(void* p, s32 n);
void func_0051F240(void) {
    s32 i;
    L* p = D_0089C190;
    for (i = 0; i < 8; i++) {
        p->a0 = 0;
        p->a4 = 1;
        p->a8 = 0;
        p->fC = 1.0f;
        p->f10 = 1.0f;
        p->f14 = 1.0f;
        p->f18 = 0.0f;
        p->f1C = 1.0f;
        p->f20 = 1.0f;
        p->f24 = 1.0f;
        p->f28 = 0.0f;
        p->f2C = 1.0f;
        p->f30 = 0.0f;
        p->f34 = 0.0f;
        p->f38 = -1.0f;
        p->f3C = 0.0f;
        p->f40 = 0.0f;
        p->f44 = -1.0f;
        p->w48[0] = 0; p->w48[1] = 0; p->w48[2] = 0; p->w48[3] = 0; p->w48[4] = 0;
        p->w48[5] = 0; p->w48[6] = 0; p->w48[7] = 0; p->w48[8] = 0; p->w48[9] = 0;
        p->h72 = 0x4000;
        p->h70 = 0;
        p->w7C = 0;
        p->f80 = 1.0f;
        func_0051F5D0(i, p->f2C);
        func_0051F420(i, p->f1C, p->f20, p->f24);
        func_0051F590(i, p->f30, p->f34, p->f38);
        func_0051F480(i, p->f3C, p->f40, p->f44);
        func_0051F3F0(i, 0);
        p++;
    }
    D_0089C688[0] = 0.5f;
    D_0089C68C[0] = 0.5f;
    D_0089C690[0] = 0.5f;
    D_0089C694[0] = 1.0f;
    func_00536370(0.5f, 0.5f, 0.5f, 1.0f);
    func_005202F0();
    func_00536840(D_00816B60, 0);
}
}
