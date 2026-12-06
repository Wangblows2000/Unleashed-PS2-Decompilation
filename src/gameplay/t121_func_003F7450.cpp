#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
struct CD_000FD0C0 { char pad[0x18]; u32 x18; char p1C[0x2C - 0x1C]; CD_000FD0C0(const CD_000FD0C0&); ~CD_000FD0C0(); };
struct E { char p0[0x140]; f32 x140, x144, x148; s32 x14C; };
struct S {
    void* x0; u16 h4; char p6[0x1C - 6]; void* vt1C; E e[8];
    char oAA0[0xACC - 0xAA0]; char oACC[0xB00 - 0xACC]; C_0084A2C0 vB00; f32 xB10, xB14, xB18; u8 bB1C;
};
extern "C" {
extern u8 D_008578B0[];
extern u8 D_0084A2C0[];
extern void* D_00871FC4;
extern char* D_00872CE8;
extern f32 D_00871FC8, D_00871FCC, D_00871FD0, D_00871FD4;
extern S* D_008735A4;
extern u8* D_008735A8;
extern u8 D_008915C0[];
extern s32 D_00763460[];
extern f32 D_007634A0[];
extern f32 D_00763480[];
void TObject_Construct(void*, s32);
void __construct_array(void*, void*, void*, int, int);
void func_003F7E40();
void func_003F7F30();
void func_000FD090(void*);
void DisplayerBase_Construct2(void*);
void* func_000FDA10(void*, int);
CD_000FD0C0 func_000FE1A0(void*);
void func_000FE160(void*, void*);
void func_000DA1A0(void*, int);
void func_000DA330(void*, int, s32, int);
void func_000DAC00(void*);
C_0084A2C0 func_001F9D00(void*);
C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
void func_003F87F0(void*);
}
extern "C" S* CVector_Construct74(S* s, s32 a, void* p, u8* q) {
    TObject_Construct(s, a);
    s->vt1C = D_008578B0;
    __construct_array(s->e, (void*)func_003F7E40, (void*)func_003F7F30, 0x150, 8);
    func_000FD090(s->oAA0);
    DisplayerBase_Construct2(s->oACC);
    *(void**)((char*)&s->vB00 + 0xC) = D_0084A2C0;
    func_001F94C0(&s->vB00);
    s->x0 = D_00871FC4;
    if (D_00872CE8) {
        CD_000FD0C0 t = func_000FE1A0(func_000FDA10(D_00872CE8 + 0xCC, 0xB));
        if (t.x18 < 0x20) {
            s->h4 |= 1;
        } else {
            func_000DA1A0(D_008915C0, 4);
            for (int i = 0; i < 4; i++) {
                func_000FE160(s->oAA0, func_000FDA10(&t, i));
                func_000DA330(D_008915C0, i, *(s32*)((char*)func_000FDA10(s->oAA0, 0) + 0x14), 0);
            }
            func_000DAC00(D_008915C0);
        }
    }
    D_008735A4 = s;
    f32 z = 0.0f;
    if (D_00871FC8 != z) {
        func_000DB420(&s->vB00, func_001F9D00(p));
    } else {
        func_000DB420(&s->vB00, C_0084A2C0(D_00871FCC, D_00871FD0, D_00871FD4));
    }
    s->xB18 = 0.8f;
    D_008735A8 = q;
    s->bB1C = *q;
    func_003F87F0(&s->vB00);
    E* e = D_008735A4->e;
    for (int i = 0; i < 8; i++, e++) {
        e->x14C = D_00763460[i];
        e->x140 = 0.071428575f * (f32)i;
        e->x144 = D_007634A0[i];
        e->x148 = D_00763480[i];
    }
    return s;
}
/* CVector_Construct74 was func_003F7450 (address 0x003F7450); evidence: analysis/naming/names.csv */
