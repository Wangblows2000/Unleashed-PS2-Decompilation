#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
class CVector;
extern "C" void func_001F94C0(CVector*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class CVector;
extern "C" CVector func_000DB420(CVector*, const CVector&);
class CMessage { public: s32 m0; char p4[8]; CMessage() : m0(0) {} virtual ~CMessage() {} };
class Message_MsgPlayerDisappear : public CMessage { public: s32 m10; Message_MsgPlayerDisappear() : m10(1) {} virtual ~Message_MsgPlayerDisappear() {} };
class Message_MsgPlayerAppear : public CMessage { public: CVector v; Message_MsgPlayerAppear(const CVector& a) { func_000DB420(&v, a); } virtual ~Message_MsgPlayerAppear() {} };
class UnkVirt_0037B180 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(const CMessage&); virtual void v113(const CMessage&); };
struct G { char p0[0x50]; s32 m50; char p54[8]; s32 m5C; s32 m60; char p64[4]; s32 m68; char p6C[4]; s32 m70; char p74[4]; s32 m78; s32 m7C; CVector m80; };
struct H { char p0[0x9B4]; f32 m9B4; };
extern "C" {
extern void* D_00872F48;
extern G* D_008733D0;
extern H* D_00872D94;
UnkVirt_0037B180* func_001ED790(void*, s32, s32);
void func_001ED810(void*, s32);
void func_004E6300();
void func_0037A5A0(G*);
void func_002AFC50(void*, s32);
void func_001F8130(s32, s32);
void func_002AF3C0(void*);
void func_002AF400(void*, s32);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00890C80[];
}
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_00890C80);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0037B180() {
    {
        func_001ED790(D_00872F48, 0, 1)->v112(Message_MsgPlayerDisappear());
    }
    G* g = D_008733D0;
    g->m5C = 0;
    g->m68 = 0;
    func_004E6300();
    if (D_008733D0->m50) {
        D_008733D0->m50 = 0;
        UnkVirt_0037B180* o = func_001ED790(D_00872F48, 1, 1);
        if (o) {
            Message_MsgPlayerAppear m(D_008733D0->m80);
            o->v113(m);
        }
    }
    func_0037A5A0(D_008733D0);
    func_001ED810(D_00872F48, 1);
    if (D_008733D0->m7C != -1) {
        func_002AFC50(Mgr(), D_008733D0->m7C);
        D_008733D0->m7C = -1;
    }
    D_008733D0->m70 = 0;
    if (D_008733D0->m78 != -1) {
        func_002AFC50(Mgr(), D_008733D0->m78);
        D_008733D0->m78 = -1;
    }
    D_008733D0->m60 = 0;
    if (D_00872D94) D_00872D94->m9B4 = 10.0f;
    for (int i = 10; i < 20; i++) func_001F8130(i, 0);
    for (int i = 23; i < 30; i++) func_001F8130(i, 0);
    for (int i = 32; i < 200; i++) func_001F8130(i, 0);
}
