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
struct SpB921080 {
    void* px;
    UnkSharedCount pn;
    SpB921080(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class Message_MsgIsForwardAutoRunMode_ENM_DAY;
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
struct Sub921080 {
    s32 a, b, c, d;
    CVector_ENM_DAY v;
    u8 bC0;
    f32 fC4, fC8, fCC;
    s32 wD0, wD4;
    Sub921080() : a(0), b(0), c(0), d(0), v(*(const CVector_ENM_DAY*)D_007C2DD0), bC0(1), fC4(0.15f), fC8(0.15f), fCC(0.03f), wD0(0), wD4(7) {}
};
struct P921080 {
    s32 w60, w64, w68, w6C, w70, w74, w78, w7C;
    f32 f80, f84;
    s32 w88, w8C;
    f32 f90, f94, f98, f9C;
    Sub921080 s;
    P921080() : w60(0), w64(0), w68(0), w6C(0), w70(0), w74(0), w78(0), w7C(0), f80(0.0f), f84(0.0f), w88(0), w8C(0), f90(0.0f), f94(0.0f), f98(1.0f), f9C(10.0f) {}
};
class Message_MsgIsForwardAutoRunMode_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b10;
    u8 pad11[3];
    s32 w14;
    Message_MsgIsForwardAutoRunMode_ENM_DAY() : b10(0), w14(4) {}
    virtual ~Message_MsgIsForwardAutoRunMode_ENM_DAY() {}
};
class UnkVirt_00921080 {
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
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(Message_MsgIsForwardAutoRunMode_ENM_DAY* h);
};
struct O921080 {
    u8 pad0[0x20];
    u8 sub20[0xCB0 - 0x20];
    f32 fCB0;
    f32 fCB4;
    f32 fCB8;
    u8 padCBC[0x1708 - 0xCBC];
    f32 f1708;
    u8 pad170C[0x1790 - 0x170C];
    s32 i1790;
};
extern "C" {
extern void* D_00872F48;
extern u8 D_009449D0[];
UnkVirt_00921080* func_001ED790(void* p, s32 a, s32 b);
void* func_001ED750(void* p, s32 a, s32 b);
UnkSharedPtr Message_MsgForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY(const P921080& p, const bool& b);
UnkSharedPtr Message_MsgGetForwardPathInfo_MakeSharedPtr_ENM_DAY(CVector_ENM_DAY* a, CVector_ENM_DAY* b, CVector_ENM_DAY* c, f32* f);
void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, void* d, SpB921080 e);
}
extern "C" f32 fabsf(f32);
extern "C" u8 func_00921080(O921080* s) {
    Message_MsgGetGroundInfo_ENM_DAY h;
    func_001ED790(D_00872F48, 0, 0)->v50(&h);
    if (!h.hit) return 0;
    P921080 p;
    {
        f32 ax = fabsf(s->fCB0);
        f32 ay = fabsf(s->fCB4);
        if (ay >= ax && ay >= fabsf(s->fCB8)) {
            p.w60 = 0;
            p.w6C = 0;
            if (s->i1790) p.w70 = 1;
            p.w74 = 0;
            p.w78 = 0;
        } else {
            p.w60 = 3;
            p.w6C = 0;
            p.w74 = 1;
            p.w78 = 1;
        }
        p.f80 = 35.0f;
        p.f84 = 40.0f;
        bool flag = false;
        p.f90 = 10.0f;
        p.f94 = 5.0f;
        p.f98 = 1.5f;
        InvokeTargetByIdWithFileLine(s->sub20, D_009449D0, 0x59A, func_001ED750(D_00872F48, 0, 0), Message_MsgForwardAutoRunMode_ENM_DAY_MakeSharedPtr_ENM_DAY(p, flag));
    }
    Message_MsgIsForwardAutoRunMode_ENM_DAY q;
    func_001ED790(D_00872F48, 0, 0)->v130(&q);
    if (q.b10) {
        CVector_ENM_DAY a;
        CVector_ENM_DAY b;
        CVector_ENM_DAY c;
        f32 f;
        InvokeTargetByIdWithFileLine(s->sub20, D_009449D0, 0x5A4, func_001ED750(D_00872F48, 0, 0), Message_MsgGetForwardPathInfo_MakeSharedPtr_ENM_DAY(&a, &b, &c, &f));
        if (f > 0.0f) s->f1708 = f / 2.0f;
        else s->f1708 = 2.9f;
    }
    return q.b10;
}
