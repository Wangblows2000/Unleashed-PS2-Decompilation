#include "common.h"
struct CVector_GAIA_2ND { f32 x, y, z; virtual ~CVector_GAIA_2ND() {} };
struct M { char b[0x40]; };
struct Q { f32 x, y, z, w; Q() {} Q& operator=(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct CMessage_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_GAIA_2ND() { unk0 = 0; }
    virtual ~CMessage_GAIA_2ND() {}
};
struct C_0086EF58 : CMessage_GAIA_2ND {
    CVector_GAIA_2ND* p;
    C_0086EF58(CVector_GAIA_2ND* v) : p(v) {}
    virtual ~C_0086EF58() {}
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_00987F40 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage_GAIA_2ND* q);
};
struct T {
    u8 p0[0xAD8]; u8 uAD8[0x1088 - 0xAD8]; f32 f1088; f32 f108C;
    u8 p1[0x59E0 - 0x1090]; f32 f59E0; u8 p2[0x59F0 - 0x59E4]; CVector_GAIA_2ND v59F0; u8 p3[0x10]; u8 b5A10;
};
extern "C" void* D_00872F48;
extern "C" void* D_00872B68;
extern "C" void* D_00872B70;
extern "C" char D_007C2DE0[];
extern "C" char D_0099D960[];
extern "C" char D_0099D970[];
extern "C" char D_0099D978[];
extern "C" void* func_00164120(void*);
extern "C" s32 func_009941A0(void*, const void*);
extern "C" void* func_0016B850(void*);
extern "C" UnkVirt_00987F40* func_001ED790(void*, s32, s32);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9F50(M*, s32);
extern "C" Q func_001F8B90(const M*);
extern "C" void func_00278BB0(T*, const Q&);
extern "C" s32 func_009894D0(T*, CVector_GAIA_2ND*, s32, s32, f32, f32);
static inline bool eq0(void* n, const void* t) { return func_009941A0(n, t) == 0; }
extern "C" void func_00988700(T* s, f32 f) {
    void* r = func_0016B850(func_001ED790(D_00872F48, 0, 0));
    C_0086EF58 q(&s->v59F0);
    Q rot;
    func_001ED790(D_00872F48, 0, 0)->v63(&q);
    if (!func_009941A0(r, D_00872B68)) {
        s->b5A10 = 0;
        void* n = func_00164120(s->uAD8);
        bool b2 = true;
        bool b1 = eq0(n, D_0099D960) || eq0(n, D_0099D970);
        if (!b1) { bool c = eq0(n, D_0099D978); if (!c) b2 = false; }
        if (!b2) func_009894D0(s, &s->v59F0, 0, 1, f, s->f1088);
        else func_009894D0(s, &s->v59F0, 0, 0, f, s->f108C);
    } else {
        if (!func_009941A0(r, D_00872B70) && !s->b5A10) s->b5A10 = 1;
    }
    M m;
    func_001FA490(&m, D_007C2DE0);
    func_001F9F50(&m, (s32)(182.04443359375f * s->f59E0));
    rot = func_001F8B90(&m);
    func_00278BB0(s, rot);
}
