#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct R { f32 x, y, z, w; };
struct CMessage_BEETLE {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage_BEETLE() { unk0 = 0; }
    virtual ~CMessage_BEETLE() {}
};
struct Message_MsgForwardAutoRunCamTargetInfo_BEETLE : CMessage_BEETLE {
    f32* p;
    CVector_BEETLE* a;
    CVector_BEETLE* b;
    CVector_BEETLE* c;
    Message_MsgForwardAutoRunCamTargetInfo_BEETLE(f32* q, CVector_BEETLE* x, CVector_BEETLE* y, CVector_BEETLE* z) : p(q), a(x), b(y), c(z) {}
    virtual ~Message_MsgForwardAutoRunCamTargetInfo_BEETLE() {}
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class UnkVirt_009955C0 {
public:
    char pad[0x1C];
    V4(0) V4(1) V4(2) V4(3) V4(4) V4(5) V4(6) V4(7) V4(8) V4(9) V4(10) V4(11) V4(12) V4(13) V4(14)
    V4(15) V4(16) V4(17) V4(18) V4(19) V4(20) V4(21) V4(22) V4(23) V4(24) V4(25) V4(26) V4(27) V4(28) V4(29)
    virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(CMessage_BEETLE* q);
};
struct O {
    u8 p0[0x598]; void* u598; u8 p1[0x7D4 - 0x59C]; f32 f7D4; f32 f7D8; u8 p2[0x7E0 - 0x7DC]; f32 f7E0; f32 f7E4;
    u8 p3[0x7F4 - 0x7E8]; s32 u7F4; u8 p4[0x800 - 0x7F8]; CVector_BEETLE u800; CVector_BEETLE u810;
};
extern "C" void* D_00872F48;
extern "C" R D_007C2DC0;
extern "C" char D_00999170[];
extern "C" char D_00999160[];
extern "C" f32 func_00238390(void*);
extern "C" UnkVirt_009955C0* func_001ED790(void*, s32, s32);
extern "C" void func_002384E0(void*, f32, CVector_BEETLE*, CVector_BEETLE*, CVector_BEETLE*);
extern "C" void func_00238560(void*, CVector_BEETLE*, f32);
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" CVector_BEETLE func_00986E90(CVector_BEETLE*, CVector_BEETLE*);
extern "C" CVector_BEETLE func_001F9510(const CVector_BEETLE&, const CVector_BEETLE&, f32);
extern "C" R func_001F8BE0(const void*, const CVector_BEETLE&);
extern "C" void func_001F8830(R*, const R*);
extern "C" void func_00278B40(O*, const CVector_BEETLE*);
extern "C" void func_00278BB0(O*, const R*);
extern "C" void func_009955C0(O* s) {
    CVector_BEETLE v0;
    CVector_BEETLE v1;
    CVector_BEETLE v2;
    CVector_BEETLE v3;
    CVector_BEETLE v4;
    CVector_BEETLE v5;
    CVector_BEETLE v6;
    R q = D_007C2DC0;
    f32 a;
    f32 k = func_00238390(s->u598);
    UnkVirt_009955C0* p = func_001ED790(D_00872F48, 0, 0);
    if (p) {
        Message_MsgForwardAutoRunCamTargetInfo_BEETLE l(&s->f7D4, &v4, &v5, &v6);
        p->v123(&l);
    }
    if (s->u7F4 == 0) s->f7D4 += 6.0f;
    else s->f7D4 -= 6.0f;
    a = s->f7D4 + s->f7E0;
    if (s->f7E0 > 0.0f) {
        if (a >= k) a -= k;
    } else {
        if (a <= 0.0f) a += k;
    }
    func_002384E0(s->u598, a, &v0, &v1, &v2);
    v0.y += s->f7E4 + s->f7D8;
    {
        CVector_BEETLE t;
        if (s->u7F4 == 0) func_00238560(s->u598, &t, a - 0.1f);
        else func_00238560(s->u598, &t, 0.1f + a);
        func_00984AF0(&v2, func_00986E90(&t, &v0));
        func_00984AF0(&v3, func_001F9510(s->u800, v2, 0.2f));
        func_00984AF0(&s->u800, v3);
    }
    v3.y = 0.0f;
    func_00984AF0(&s->u810, func_001F9510(s->u810, v1, 0.2f));
    q = func_001F8BE0(D_00999170, s->u810);
    R q2;
    q2 = func_001F8BE0(D_00999160, v3);
    func_001F8830(&q, &q2);
    func_00278BB0(s, &q);
    func_00278B40(s, &v0);
}
