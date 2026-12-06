#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
class CMessage_ENM_DAY {
public:
    s32 a;
    u8 pad4[8];
    CMessage_ENM_DAY() : a(0) {}
    virtual ~CMessage_ENM_DAY() {}
};
class Message_MsgIsForwardAutoRunMode_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b;
    s32 n;
    Message_MsgIsForwardAutoRunMode_ENM_DAY() { b = 0; n = 4; }
    virtual ~Message_MsgIsForwardAutoRunMode_ENM_DAY() {}
};
class Message_MsgSetPosition_ENM_DAY : public CMessage_ENM_DAY {
public:
    CVector_ENM_DAY v;
    Message_MsgSetPosition_ENM_DAY(const CVector_ENM_DAY& p) : v(p) {}
    virtual ~Message_MsgSetPosition_ENM_DAY() {}
};
class V1ED {
public:
    char pad[0x1C];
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
    virtual void v45();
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
    virtual void v64(Message_MsgSetPosition_ENM_DAY* e);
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
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130(Message_MsgIsForwardAutoRunMode_ENM_DAY* e);
};
struct S_0091DAC0 {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x520 - 6];
    CVector_ENM_DAY v520;
    u8 pad530[0x994 - 0x530];
    s32 i994;
    u8 pad998[0xA80 - 0x998];
    void* pA80;
    u8 padA84[0xC80 - 0xA84];
    s32 iC80;
    u8 padC84[4];
    s32 iC88;
    u8 padC8C[0xC98 - 0xC8C];
    f32 fC98;
    s32 iC9C;
    CVector_ENM_DAY vCA0;
    CVector_ENM_DAY vCB0;
    CVector_ENM_DAY vCC0;
    CVector_ENM_DAY vCD0;
    CVector_ENM_DAY vCE0;
    CVector_ENM_DAY vCF0;
    CVector_ENM_DAY vD00;
    u8 padD10[0xD24 - 0xD10];
    s32 iD24;
    u8 padD28[0x1640 - 0xD28];
    void* p1640;
    u8 pad1644[0x16FC - 0x1644];
    s32 i16FC;
    u8 pad1700[0x1790 - 0x1700];
    s32 i1790;
};
extern "C" {
extern void* D_00872F48;
extern void* D_00872FAC;
extern f32 D_0087368C;
extern f32 D_00873688;
V1ED* func_001ED790(void* p, s32 a, s32 b);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
CVector_ENM_DAY func_00920F40(void* s);
f32 func_00238880(void* p, const CVector_ENM_DAY& v, f32 a, f32 b);
void func_002384D0(void* p, f32 h);
void func_00926620(void* s);
void func_009203E0(void* s);
void func_009228B0(void* s);
void func_00922AD0(void* s);
s32 func_00921080(void* s);
CVector_ENM_DAY func_00923390(void* s, f32 a, f32 b, s32 c);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void Vec3_Normalize(CVector_ENM_DAY* v);
f32 func_001F93A0(const CVector_ENM_DAY* v);
CVector_ENM_DAY func_001F9510(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, f32 f);
void func_002382F0(void* p, CVector_ENM_DAY* v);
void func_00921BC0(void* s);
void func_0091E400(void* s);
void func_00922FD0(void* s);
void func_00238480(void* p, CVector_ENM_DAY* v);
CVector_ENM_DAY func_0091FAB0(void* s, CVector_ENM_DAY a, CVector_ENM_DAY b);
CVector_ENM_DAY func_0091F990(void* s, CVector_ENM_DAY a, CVector_ENM_DAY b);
s32 func_00201E90(void* p, CVector_ENM_DAY* a, CVector_ENM_DAY* b, CVector_ENM_DAY* c, CVector_ENM_DAY* d, void* e);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
void func_001F92F0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
}
extern "C" void func_0091DAC0(S_0091DAC0* s, f32 dt) {
    if (s->pA80 == 0) return;
    Message_MsgIsForwardAutoRunMode_ENM_DAY ev;
    func_001ED790(D_00872F48, 0, 0)->v130(&ev);
    s->iD24 = (s32)((f32)s->iD24 + dt);
    s->fC98 = dt;
    s->iC9C = s->iD24;
    func_008CF260(&s->vCD0, s->vCC0);
    f32 h;
    if (s->i1790 != 0 && ev.b != 0) h = D_0087368C;
    else {
        CVector_ENM_DAY t = func_00920F40(s);
        h = func_00238880(s->pA80, t, 100.0f, 1.0f);
    }
    func_002384D0(s->pA80, h);
    func_008CF260(&s->vCF0, s->vCE0);
    func_001F94C0(&s->vCE0);
    if (s->iC88 == 0) {
        func_00926620(s);
        if (s->i994 == 1) return;
    }
    func_009203E0(s);
    func_009228B0(s);
    func_00922AD0(s);
    if (s->h4 & 1) return;
    if (s->i16FC != 0 && func_00921080(s)) s->i16FC = 0;
    {
        CVector_ENM_DAY a(s->vCC0);
        CVector_ENM_DAY b;
        CVector_ENM_DAY c;
        CVector_ENM_DAY d;
        func_008CF260(&b, func_00923390(s, 10.0f, 0.0f, 2));
        func_008CF260(&c, func_00923390(s, 10.0f, 10.0f, 2));
        func_008CF260(&d, func_008D0AE0(c, b));
        d.y = 0.0f;
        Vec3_Normalize(&d);
        if (func_001F93A0(&d)) {
            func_008CF260(&s->vCA0, func_001F9510(s->vCA0, d, 0.5f));
            Vec3_Normalize(&s->vCA0);
        }
        func_002382F0(s->pA80, &s->vCB0);
        Vec3_Normalize(&s->vCB0);
    }
    func_00921BC0(s);
    if (s->iC80 != 0) func_0091E400(s);
    func_00922FD0(s);
    func_008CF260(&s->vD00, func_00920F40(s));
    if (s->i1790 != 0 && s->i994 != 9 && s->i994 != 8 && ev.b != 0) {
        CVector_ENM_DAY p;
        func_00238480(s->pA80, &p);
        f32 off = D_00873688;
        if (off >= 0.0f) off += 0.5f; else off -= 0.5f;
        {
            CVector_ENM_DAY q = func_008D0870(p, CVector_ENM_DAY(0.0f, 0.5f, 0.0f));
            CVector_ENM_DAY r = func_008D0AE0(q, func_0091FAB0(s, CVector_ENM_DAY(off, 0.0f, 0.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f)));
            CVector_ENM_DAY hit;
            CVector_ENM_DAY nrm;
            if (func_00201E90(s->p1640, &hit, &nrm, &q, &r, D_00872FAC)) {
                CVector_ENM_DAY dd = func_008D0AE0(hit, q);
                if (D_00873688 > 0.0f) {
                    func_001F92E0(&dd, func_0091FAB0(s, CVector_ENM_DAY(0.5f, 0.0f, 0.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f)));
                } else {
                    func_001F92F0(&dd, func_0091FAB0(s, CVector_ENM_DAY(0.5f, 0.0f, 0.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f)));
                }
                func_001F92E0(&p, dd);
                D_00873688 = -func_0091F990(s, dd, CVector_ENM_DAY(0.0f, 1.0f, 0.0f)).x;
            } else {
                func_001F92F0(&p, func_0091FAB0(s, CVector_ENM_DAY(D_00873688, 0.0f, 0.0f), CVector_ENM_DAY(0.0f, 1.0f, 0.0f)));
            }
        }
        p.y = func_00920F40(s).y;
        Message_MsgSetPosition_ENM_DAY ev2(p);
        func_001ED790(D_00872F48, 0, 0)->v64(&ev2);
        func_008CF260(&s->vD00, p);
    }
}
