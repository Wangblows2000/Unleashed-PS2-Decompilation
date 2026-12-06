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
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_002C1A00(void*, s32, s32);
struct M2 { u8 b0; char p1[7]; void* p8; };
extern M2* D_00873264;
extern s8 D_008743D0;
extern "C" u8 D_0099FDB0[];
extern "C" u8 D_0099FD98[];
static inline M2* Mgr2() {
    if (!D_00873264) {
        if (!D_008743D0) {
            func_002C2510(D_0099FDB0);
            __register_global_object(D_0099FDB0, (void*)func_002C2570, D_0099FD98);
            D_008743D0 = 1;
        }
        D_00873264 = (M2*)D_0099FDB0;
    }
    return D_00873264;
}
static inline void play(s32 id, s32 k) {
    M2* m = Mgr2();
    if (m && m->b0 && m->p8) func_002C1A00(m->p8, id, k);
}
extern "C" void func_001F9760(void*, const void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct CMessage_LANCER { s32 a; char pad[8]; CMessage_LANCER() : a(0) {} virtual ~CMessage_LANCER() {} };
struct C_0086DB00 : CMessage_LANCER { u8 b; C_0086DB00() : b(0) {} virtual ~C_0086DB00() {} };
struct Message_MsgSetPosition_LANCER : CMessage_LANCER { CVector_LANCER v; Message_MsgSetPosition_LANCER(const CVector_LANCER& p) : v(p) {} virtual ~Message_MsgSetPosition_LANCER() {} };
struct Message_MsgResetVelocity_LANCER : CMessage_LANCER { Message_MsgResetVelocity_LANCER() {} virtual ~Message_MsgResetVelocity_LANCER() {} };
struct G0 { u8 p[0x1C]; };
struct G : G0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(const Message_MsgResetVelocity_LANCER&);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64(const Message_MsgSetPosition_LANCER&);
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105(const C_0086DB00&);
};
struct V26B { u8 p[0x1C]; };
struct H { u8 p[0xC0]; s32 wC0; };
struct Q994 { u8 p[0xF0]; s32 wF0; };
struct E : V26B {
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26(f32, s32, s32, s32);
    u8 p20[0x994 - 0x20]; Q994* p994; u8 p998[0x9F4 - 0x998]; s32 w9F4; u8 p9F8[0xAC0 - 0x9F8]; s32 wAC0;
    u8 pAC4[0x115C - 0xAC4]; u8 u115C[0x1198 - 0x115C]; u8 u1198[0x11AC - 0x1198]; s32 w11AC;
    u8 p11B0[0x1220 - 0x11B0]; H* p1220; u8 p1224[0xCD4 - 0xCD4];
};
struct EX { u8 p[0xCD4]; s32 wCD4; u8 p2[0xD04 - 0xCD8]; s32 wD04; };
struct S { u8 p[0x5C]; s32 w5C; s32 w60; Q994* w64; s32 w68; s32 w6C; s32 w70; s32 w74; s32 w78; s32 w7C; f32 f80; };
struct GD { u8 p[0x7EC]; s32 w7EC; };
extern GD* D_00872CE8;
extern void* D_00872F48;
extern "C" char D_0099D460[];
extern "C" const CVector_LANCER D_0099D000;
extern "C" E* func_00164070(S*);
extern "C" void func_009909A0(S*, s32);
extern "C" G* func_001ED790(void*, s32, s32);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void func_00990BF0(S*);
extern "C" void func_00988E30(E*, void*, s32, s32);
extern "C" void func_00447FE0(Q994*, s32, s32, f32);
extern "C" UnkSharedPtr Message_MsgFinishForwardAutoRunMode_LANCER_MakeSharedPtr_LANCER();
struct SP2 { void* px; UnkSharedCount pn; SP2(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {} };
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, void*, SP2);
extern "C" void BossEggLancer_CStateDie_vfunc04_LANCER(S* s) {
    E* e = func_00164070(s);
    s->w64 = e->p994;
    e->e26(0.2f, 1, 0, 0);
    e->wAC0 = 0;
    s->w5C = -1;
    s->w60 = -1;
    s->w7C = 0;
    func_009909A0(s, 0);
    ((EX*)e)->wD04 = 0;
    ((EX*)e)->wCD4 = 1;
    e->w9F4 = 0;
    G* g = func_001ED790(D_00872F48, 0, 0);
    if (g) {
        C_0086DB00 t;
        g->v105(t);
    }
    s->w78 = -1;
    s->w68 = 0;
    s->w6C = 0;
    s->w70 = 0;
    s->w74 = 0;
    func_00990BF0(s);
    e->p1220->wC0 = 0;
    func_00988E30(e, e->u115C, 0, 0);
    func_00988E30(e, e->u1198, 0, 1);
    play(5, 2);
    func_00447FE0(s->w64, 8, 0, 0.0f);
    s->w64->wF0 = 1;
    if (e->w11AC != 2) {
        D_00872CE8->w7EC = 0;
        InvokeTargetByIdWithFileLine((char*)e + 0x20, D_0099D460, 0x1150, func_001ED750(D_00872F48, 0, 0), Message_MsgFinishForwardAutoRunMode_LANCER_MakeSharedPtr_LANCER());
        CVector_LANCER a(D_0099D000);
        a.y += 1.0f;
        Message_MsgSetPosition_LANCER o1(a);
        func_001ED790(D_00872F48, 0, 0)->v64(o1);
        Message_MsgResetVelocity_LANCER o2;
        func_001ED790(D_00872F48, 0, 0)->v45(o2);
        s->f80 = 80.0f;
    } else {
        s->f80 = 100.0f;
    }
}
