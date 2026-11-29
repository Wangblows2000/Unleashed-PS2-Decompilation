#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; } __attribute__((aligned(16)));
struct Q { f32 q[4]; } __attribute__((aligned(16)));
struct Ent { char pad[8]; char* f8; char padC[8]; s32 f14; };
struct P { char pad[0x20]; s32 f20; char pad24[4]; f32 f28; char pad2C[4]; f32 f30; f32 f34; f32 f38; char pad3C[4]; s32 f40; };
struct G { char pad[0x120]; char m120[0x40]; };
struct H { char pad[0x6F8]; void* f6F8; };
struct O {
    char pad0[0x78]; P* f78;
    char pad7C[0xF8 - 0x7C]; char mF8[0x114 - 0xF8]; s32 f114;
    char pad118[0x150 - 0x118]; char m150[0x40]; char m190[0x40];
    s32 f1D0; char p1D4; u8 b1D5; char p1D6; u8 b1D7; s32 f1D8;
};
extern "C" {
s32 func_0038D6F0(O*, P*);
Ent* func_000FDA10(void*, s32);
s32 func_00681DD8(P*, char*, s32);
void func_001FA490(M*, void*);
void func_001FA0A0(M*);
void func_001FA2C0(M*, s32);
void func_001F9D70(M*, C_0084A2C0*);
void func_000ED0C0(H*, C_0084A2C0*, Q*);
void func_001FA1B0(M*, Q*);
s32 func_00298870(void*, s32);
void func_00299690(void*, s32, s32);
void func_002996F0(void*, s32, M*);
void func_00299760(void*, s32, f32);
void func_002995F0(void*, s32, s32);
void func_00299740(void*, s32, f32);
void func_00299780(void*, s32);
extern G* D_00872F48;
extern H* D_00872CE8;
extern s32 D_00872D94;
extern f32 D_008709A8;
}
extern "C" s32 func_0038AF60(O* self, P* p) {
    s32 found;
    s32 i;
    s32 key;
    s32 n;
    key = func_0038D6F0(self, p);
    n = self->f114;
    found = -1;
    for (i = 0; i < n; i++) {
        if (!func_00681DD8(p, func_000FDA10(self->mF8, i)->f8, key)) {
            found = i;
            break;
        }
    }
    if (found < 0) return 1;
    M m;
    switch (p->f20) {
    case 0:
        func_001FA490(&m, D_00872F48->m120);
        break;
    case 1:
        if (self->b1D7 == 1) {
            func_001FA490(&m, self->m150);
        } else if (!D_00872D94) {
            return 0;
        } else {
            C_0084A2C0 v;
            Q q;
            func_000ED0C0(D_00872CE8, &v, &q);
            M m2;
            func_001FA1B0(&m2, &q);
            func_001FA490(&m, &m2);
            func_001F9D70(&m, &v);
        }
        break;
    case 2:
        func_001FA490(&m, self->m190);
        break;
    case 3:
        func_001FA490(&m, self->m150);
        break;
    case 4: {
        func_001FA0A0(&m);
        M m3;
        func_001FA2C0(&m3, p->f40);
        C_0084A2C0 t(p->f30, p->f34, p->f38);
        func_001F9D70(&m, &t);
        break;
    }
    }
    void* s = D_00872CE8->f6F8;
    self->f1D0 = func_00298870(s, 4);
    s32 x = 0;
    if (found >= 0) x = func_000FDA10(self->mF8, found)->f14;
    func_00299690(s, self->f1D0, x);
    M tmp;
    func_001FA490(&tmp, &m);
    func_002996F0(s, self->f1D0, &tmp);
    func_00299760(s, self->f1D0, p->f28 * D_008709A8);
    func_002995F0(s, self->f1D0, 1);
    func_00299740(s, self->f1D0, 0.0f);
    func_00299780(s, self->f1D0);
    func_001FA490((M*)self->m190, &m);
    self->f78 = p;
    self->b1D5 = 0;
    self->f1D8 = 0;
    return 1;
}
