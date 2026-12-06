#include "common.h"
extern "C" void* D_00872F48;
extern "C" char D_007E99F8[];
extern "C" char D_007E9A30[];
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } CVector(const CVector& s) { func_001F9760(this, &s); } virtual ~CVector() {} };
struct Q_00359040 { f32 m[16]; };
class CMessage { public: s32 a; s32 b; s32 c; CMessage() : a(0) {} virtual ~CMessage() {} };
class Message_MsgIsInvincible : public CMessage { public: u8* found; Message_MsgIsInvincible(u8* f) : found(f) {} virtual ~Message_MsgIsInvincible() {} };
class Message_MsgIsPlayerDamaging : public CMessage { public: u8 found; Message_MsgIsPlayerDamaging() : found(0) {} virtual ~Message_MsgIsPlayerDamaging() {} };
class UnkVirt_00359040 { public: char pad[0x1C]; virtual void v0(void*); virtual void v1(void*); virtual void v2(void*); virtual void v3(void*); virtual void v4(void*); virtual void v5(void*); virtual void v6(void*); virtual void v7(void*); virtual void v8(void*); virtual void v9(void*); virtual void v10(void*); virtual void v11(void*); virtual void v12(void*); virtual void v13(void*); virtual void v14(void*); virtual void v15(void*); virtual void v16(void*); virtual void v17(void*); virtual void v18(void*); virtual void v19(void*); virtual void v20(void*); virtual void v21(void*); virtual void v22(void*); virtual void v23(void*); virtual void v24(void*); virtual void v25(void*); virtual void v26(void*); virtual void v27(void*); virtual void v28(void*); virtual void v29(void*); virtual void v30(void*); virtual void v31(void*); virtual void v32(void*); virtual void v33(void*); virtual void v34(void*); virtual void v35(void*); virtual void v36(void*); virtual void v37(void*); virtual void v38(void*); virtual void v39(void*); virtual void v40(void*); virtual void v41(void*); virtual void v42(void*); virtual void v43(void*); virtual void v44(void*); virtual void v45(void*); virtual void v46(void*); virtual void v47(void*); virtual void v48(void*); virtual void v49(void*); virtual void v50(void*); virtual void v51(void*); virtual void v52(void*); virtual void v53(void*); virtual void v54(void*); virtual void v55(void*); virtual void v56(void*); virtual void v57(void*); virtual void v58(void*); virtual void v59(void*); virtual void v60(void*); virtual void v61(void*); virtual void v62(void*); virtual void v63(void*); virtual void v64(void*); virtual void v65(void*); virtual void v66(void*); virtual void v67(void*); virtual void v68(void*); virtual void v69(void*); virtual void v70(void*); virtual void v71(void*); virtual void v72(void*); virtual void v73(void*); virtual void v74(void*); virtual void v75(void*); virtual void v76(void*); virtual void v77(void*); virtual void v78(void*); virtual void v79(void*); virtual void v80(void*); virtual void v81(void*); virtual void v82(void*); virtual void v83(void*); virtual void v84(void*); virtual void v85(void*); virtual void v86(void*); virtual void v87(void*); virtual void v88(void*); virtual void v89(void*); virtual void v90(void*); virtual void v91(void*); virtual void v92(void*); virtual void v93(void*); virtual void v94(void*); virtual void v95(void*); virtual void v96(void*); virtual void v97(void*); virtual void v98(void*); virtual void v99(void*); virtual void v100(void*); virtual void v101(void*); virtual void v102(void*); virtual void v103(void*); virtual void v104(void*); virtual void v105(void*); virtual void v106(void*); virtual void v107(void*); virtual void v108(void*); virtual void v109(void*); virtual void v110(void*); virtual void v111(void*); virtual void v112(void*); virtual void v113(void*); virtual void v114(void*); virtual void v115(void*); virtual void v116(void*); virtual void v117(void*); virtual void v118(void*); virtual void v119(void*); virtual void v120(void*); virtual void v121(void*); virtual void v122(void*); virtual void v123(void*); virtual void v124(void*); virtual void v125(void*); virtual void v126(void*); virtual void v127(void*); virtual void v128(void*); virtual void v129(void*); virtual void v130(void*); virtual void v131(void*); virtual void v132(void*); virtual void v133(void*); virtual void v134(void*); virtual void v135(void*); virtual void v136(void*); virtual void v137(void*); virtual void v138(void*); virtual void v139(void*); virtual void v140(void*); virtual void v141(void*); };
struct It_00359040 { void* p; It_00359040(void* q) : p(q) {} It_00359040(const It_00359040& o) : p(o.p) {} };
struct List_00359040;
extern "C" void func_00109CA0(List_00359040*);
extern "C" It_00359040 func_00109B10(List_00359040*, It_00359040, It_00359040);
struct List_00359040 {
    s32 size;
    void* prev;
    void* next;
    List_00359040() { func_00109CA0(this); }
    ~List_00359040() { func_00109B10(this, It_00359040(next), It_00359040(&prev)); }
};
class UnkVirt2_00359040 { public: long use; long weak; virtual ~UnkVirt2_00359040(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
    void add_ref() { ++use; }
};
struct SC_00359040 {
    UnkVirt2_00359040* pi;
    SC_00359040(const SC_00359040& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC_00359040() { if (pi) pi->release(); }
};
struct SP_00359040 {
    void* px;
    SC_00359040 pn;
};
extern "C" void* func_001ED750(void*, int, int);
extern "C" UnkVirt_00359040* func_001ED790(void*, int, int);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FD0F0(void*, List_00359040*, int);
extern "C" int func_00357EB0(int);
extern "C" Q_00359040 func_001F9E20(void*);
extern "C" CVector func_001DA790(const Q_00359040&, const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" CVector func_001F9C80(void*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" SP_00359040 Message_MsgDamage_MakeSharedPtr_3(int*, const CVector&, const CVector&);
extern "C" void func_0010BD30(void*, void*, int, void*, f32, SP_00359040);
extern "C" void func_00359650(void*, int);
extern "C" void GimEvilPendulum_SendDamageToPlayer(char* self) {
    u8 found;
    int t;
    List_00359040 lst;
    void* obj = func_001ED750(D_00872F48, 0, 0);
    CVector pos(*(CVector*)((char*)D_00872F48 + 0xF0));
    CVector dir;
    CVector up;
    func_001FD0F0(func_00109540(self, 0), &lst, 0);
    if (lst.size == 0) return;
    {
        UnkVirt_00359040* o = func_001ED790(D_00872F48, 0, 0);
        found = 0;
        Message_MsgIsInvincible vis(&found);
        o->v141(&vis);
        if (found) return;
    }
    {
        UnkVirt_00359040* o = func_001ED790(D_00872F48, 0, 0);
        Message_MsgIsPlayerDamaging vis;
        o->v97(&vis);
        if (vis.found) return;
    }
    t = func_00357EB0(*(s32*)(self + 0x1A0));
    func_000DB420(&dir, func_001DA790(func_001F9E20(self + 0xC0), pos));
    func_000DB420(&up, func_0016F6D0(func_001F9C80(self + 0xC0), *(f32*)(D_007E99F8 + *(s32*)(self + 0x1A0) * 28)));
    if (dir.z < 0.0f) func_000DB420(&up, func_0016FF70(up));
    {
        SP_00359040 sp = Message_MsgDamage_MakeSharedPtr_3(&t, pos, up);
        func_0010BD30(self + 0x20, D_007E9A30, 0x202, obj, 0.0f, sp);
    }
    func_00359650(self, 1);
}
/* GimEvilPendulum_SendDamageToPlayer was func_00359040 (address 0x00359040); evidence: analysis/naming/names.csv */
