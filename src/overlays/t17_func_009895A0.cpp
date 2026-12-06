#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
struct CVector_LANCER;
extern "C" void func_001F94C0(CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() { func_001F94C0(this); }
    virtual ~CVector_LANCER() {}
};
class CMessage_LANCER { public: s32 a; char pad[8]; CMessage_LANCER() : a(0) {} virtual ~CMessage_LANCER() {} };
class C_0086DB00 : public CMessage_LANCER { public: u8 b; C_0086DB00(u8 v) : b(v) {} virtual ~C_0086DB00() {} };
class Message_MsgGetGroundInfo_LANCER : public CMessage_LANCER { public: CVector_LANCER m; s32 u20; u8 flag; Message_MsgGetGroundInfo_LANCER() {} virtual ~Message_MsgGetGroundInfo_LANCER() {} };
class UnkVirt_009895A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(CMessage_LANCER*);
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(CMessage_LANCER*);
};
struct Sp_009895A0 { void* px; UnkSharedCount pn; };
struct Arg_009895A0 { s32 v; };
struct O_009895A0 { u8 u0[0x20]; u8 u20[0xF60]; u8 uF80[4]; };
extern "C" void* D_00872F48;
extern "C" u8 D_0099D460[];
extern "C" UnkVirt_009895A0* func_001ED790(void*, s32, s32);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" Sp_009895A0 func_00994060(void*);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, Sp_009895A0 sp);
extern "C" s32 func_009895A0(O_009895A0* s, Arg_009895A0 a) {
    UnkVirt_009895A0* o = func_001ED790(D_00872F48, 0, 0);
    if (!o) return 1;
    if (a.v) {
        C_0086DB00 c(1);
        o->v105(&c);
    }
    Message_MsgGetGroundInfo_LANCER q;
    o->v50(&q);
    if (q.flag) {
        Sp_009895A0 sp = func_00994060(s->uF80);
        InvokeTargetByIdWithFileLine(s->u20, D_0099D460, 0x8CA, func_001ED750(D_00872F48, 0, 0), sp);
        return 1;
    }
    return 0;
}
