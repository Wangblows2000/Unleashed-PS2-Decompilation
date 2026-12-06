#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
class CMessage_PHOENIX {
public:
    s32 n; u8 pad[8];
    CMessage_PHOENIX() : n(0) {}
    virtual ~CMessage_PHOENIX() {}
};
class C_0086BB38 : public CMessage_PHOENIX {
public:
    CVector_PHOENIX v;
    C_0086BB38(const CVector_PHOENIX& a) : v(a) {}
    virtual ~C_0086BB38() {}
};
class UnkVirt_0099A150 {
public:
    u8 pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(const C_0086BB38&);
};
struct Q { u8 b[0x40]; };
struct O {
    u8 p0[0x4D0]; Q m4D0; u8 p1[0x520 - 0x510]; CVector_PHOENIX u520;
    u8 p2[0x9B8 - 0x530]; s32 u9B8; u8 p3[0xA04 - 0x9BC]; s32 uA04; s32 uA08;
    u8 p4[0xA48 - 0xA0C]; f32 uA48; u8 p5[0xB54 - 0xA4C]; f32 uB54;
    u8 p6[0xCF0 - 0xB58]; s32 uCF0; s32 uCF4; u8 p7[0xE34 - 0xCF8]; void* uE34;
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
    void SetState(s32 n);
};
typedef void (O::*PM)();
inline void O::SetState(s32 n) {
    PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
    uA08 = uA04;
    uA04 = n;
    u9B8 = 0;
    (this->*tab[uA04])();
}

struct K { u8 p[0xF0]; CVector_PHOENIX vF0; };
extern K* D_00872F48;
extern void* D_008733FC;
extern "C" void func_00990180(O*);
extern "C" void func_0038AF30(void*, s32);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" void func_001F9D70(Q*, const CVector_PHOENIX&);
extern "C" UnkVirt_0099A150* func_001ED790(void*, s32, s32);
extern "C" void func_003D3BC0(void*, const CVector_PHOENIX&);
extern "C" void func_00988A70(O*, s32);
static inline void UpdPos(O* s, const Q& m) {
    func_00984190(s->u520, func_001F9D00(m));
    func_001F9D70(&s->m4D0, s->u520);
}
extern "C" void func_0099A150(O* s) {
    func_00990180(s);
    if (s->uCF0 == 0) {
        func_0038AF30(D_008733FC, 0);
        Q m;
        func_009875B0(s, 0x13, &m);
        UpdPos(s, m);
        UnkVirt_0099A150* o = func_001ED790(D_00872F48, 0, 0);
        if (o) {
            CVector_PHOENIX a(D_00872F48->vF0);
            o->v64(C_0086BB38(CVector_PHOENIX(a.x, s->uB54, a.z)));
        }
        s->uCF4++;
        if (s->uA48 <= 0.0f) {
            s->uA48 = 0.0f;
            func_003D3BC0(s->uE34, s->u520);
            s->SetState(13);
        } else {
            func_00988A70(s, 1);
            s->SetState(15);
        }
    }
}
