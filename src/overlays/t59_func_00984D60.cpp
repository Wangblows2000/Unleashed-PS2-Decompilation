#include "common.h"
struct Q { u8 b[0x40]; };
struct V { u8 b[0x10]; };
struct B1 {};
struct B2 {};
class CC_001FE730 : public B1 { public: CC_001FE730(s32 n); u8 b[0x10]; };
class CC_001FE690 : public B1 { public: CC_001FE690(); u8 b[0x10]; };
class CC_001FE6E0 : public B2 { public: CC_001FE6E0(); u8 b[0x10]; };
class CC_001FE960 : public B2 { public: CC_001FE960(s32 n); u8 b[0x10]; };
struct Tt { u8 b[0x10]; };
extern "C" Q D_007C2DE0;
extern "C" void* D_00872F94;
extern "C" void* D_00872F58;
extern "C" s32 D_0098F9D0[];
extern "C" V D_0098DFB0[];
extern "C" void func_0023AD20(void*);
extern "C" void func_0023B0A0(void*, s32);
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001FA0B0(Q*, V*);
extern "C" s32 func_001FEF90(void*, const B1&, const B2&);
extern "C" void func_00984FB0(void*, s32, Q*);
extern "C" void* func_00552A30(void*, u32, s32);
extern "C" void func_00988050(Tt*, s32);
extern "C" void func_009890F0(Tt*, s32);
class CC_hkpSphereShape {
public:
    CC_hkpSphereShape(f32 f);
    void* operator new(u32 n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
    u8 pad[0x20];
};
struct S { u8 p0[0xE4C]; f32 fE4C; f32 fE50; u8 p1[0xFD0 - 0xE54]; CC_hkpSphereShape* o[3]; s32 h[3]; };
extern "C" s32 func_0023AD70(S*, Tt*, CC_hkpSphereShape*, s32, Q*);
extern "C" void func_00984D60(S* s) {
    Tt t;
    Q m;
    s32 r;
    f32 f;
    func_0023AD20(s);
    for (u32 i = 0; i < 3; i++) {
        func_001FA490(&m, &D_007C2DE0);
        if (i == 0) {
            r = func_001FEF90(D_00872F94, CC_001FE730(0x13), CC_001FE6E0());
            f = s->fE4C;
        } else {
            r = func_001FEF90(D_00872F94, CC_001FE690(), CC_001FE960(0x10));
            f = s->fE50;
        }
        func_00984FB0(s, D_0098F9D0[i], &m);
        func_001FA0B0(&m, &D_0098DFB0[i]);
        s->o[i] = new CC_hkpSphereShape(f);
        func_00988050(&t, D_0098F9D0[i]);
        s->h[i] = func_0023AD70(s, &t, s->o[i], r, &m);
        func_009890F0(&t, -1);
    }
    func_0023B0A0(s, 1);
}
