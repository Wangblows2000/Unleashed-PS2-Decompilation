#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* v);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) ++pi_->use_count_;
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
struct SpB912E70 {
    void* px;
    UnkSharedCount pn;
    SpB912E70(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class CMessage_ENM_DAY {
public:
    s32 unk0;
    u8 pad4[8];
    CMessage_ENM_DAY() : unk0(0) {}
    virtual ~CMessage_ENM_DAY() {}
};
class Message_MsgGetGroundInfo_ENM_DAY : public CMessage_ENM_DAY {
public:
    CVector_ENM_DAY v;
    u8 pad20[4];
    u8 hit;
    u8 pad25[0x13];
    virtual ~Message_MsgGetGroundInfo_ENM_DAY() {}
};
extern "C" u8 D_007C2DD0[];
struct Sub912E70 {
    s32 a, b, c, d;
    CVector_ENM_DAY v;
    u8 bC0;
    f32 fC4, fC8, fCC;
    s32 wD0, wD4;
    Sub912E70() : a(0), b(0), c(0), d(0), v(*(const CVector_ENM_DAY*)D_007C2DD0), bC0(1), fC4(0.15f), fC8(0.15f), fCC(0.03f), wD0(0), wD4(7) {}
};
struct P912E70 {
    s32 w60, w64, w68, w6C, w70, w74, w78, w7C;
    f32 f80, f84;
    s32 w88, w8C;
    f32 f90, f94, f98, f9C;
    Sub912E70 s;
    P912E70() : w60(0), w64(0), w68(0), w6C(0), w70(0), w74(0), w78(0), w7C(0), f80(0.0f), f84(0.0f), w88(0), w8C(0), f90(0.0f), f94(0.0f), f98(1.0f), f9C(10.0f) {}
};
class UnkVirt_00912E70 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49();
    virtual void v50(Message_MsgGetGroundInfo_ENM_DAY* h);
};
struct O912E70 {
    u8 pad0[0x20];
    u8 sub20[0xBAC - 0x20];
    f32 fBAC;
    u8 padBB0[0xD3C - 0xBB0];
    s32 iD3C;
};
extern "C" {
extern void* D_00872F48;
extern u8 D_00943E30[];
UnkVirt_00912E70* func_001ED790(void* p, s32 a, s32 b);
void* func_001ED750(void* p, s32 a, s32 b);
UnkSharedPtr Message_MsgForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY(const P912E70& p, const bool& b);
UnkSharedPtr Message_MsgGetForwardPathInfo_MakeSharedPtr_ENM_DAY(CVector_ENM_DAY* a, CVector_ENM_DAY* b, CVector_ENM_DAY* c, f32* f);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, void* d, SpB912E70 e);
}
extern "C" s32 func_00912E70(O912E70* s) {
    if (s->iD3C) {
        Message_MsgGetGroundInfo_ENM_DAY h;
        func_001ED790(D_00872F48, 0, 0)->v50(&h);
        if (!h.hit) return 0;
        P912E70 p;
        p.f80 = 35.0f;
        p.f84 = 40.0f;
        p.f90 = 1.2f;
        p.f94 = 1.1f;
        bool flag = false;
        p.f98 = 1.2f;
        p.w60 = 0;
        p.w6C = 0;
        p.w74 = 0;
        p.w78 = 0;
        InvokeTargetByIdWithFileLine(s->sub20, D_00943E30, 0x570, func_001ED750(D_00872F48, 0, 0), Message_MsgForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY(p, flag));
    }
    CVector_ENM_DAY a;
    CVector_ENM_DAY b;
    CVector_ENM_DAY c;
    f32 f;
    InvokeTargetByIdWithFileLine(s->sub20, D_00943E30, 0x576, func_001ED750(D_00872F48, 0, 0), Message_MsgGetForwardPathInfo_MakeSharedPtr_ENM_DAY(&a, &b, &c, &f));
    if (f > 0.0f) s->fBAC = f / 2.0f;
    else s->fBAC = 2.9f;
    return 1;
}
