// Family template: f = func_@A0@(this, this->word@N0@); r = func_@A1@(D_@A2@, 0, 0); if r, sends a message
// object (class C_@A4@ derived from C_@A3@, vptrs at +0xC; word +0 = 0, float +0x10 = f) through virtual slot
// 119 of r (vptr +0x1C). Seed ENM_DAY 0x00930960. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W15NpBase1C_@SELF@ { u8 pad[0x1C]; };
struct W15Enemy_@SELF@ : W15NpBase1C_@SELF@ {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(void* msg);
};
struct C_@A3@ {
    s32 id;
    u32 unk4;
    u32 unk8;
    C_@A3@() : id(0) {}
    virtual ~C_@A3@() {}
};
struct C_@A4@ : C_@A3@ {
    f32 value;
    C_@A4@(f32 v) : value(v) {}
    virtual ~C_@A4@() {}
};
extern "C" f32 func_@A0@(void* s, s32 w);
extern "C" W15Enemy_@SELF@* func_@A1@(void* g, s32 a, s32 b);
extern "C" void* D_@A2@;
extern "C" void func_@SELF@(u8* s) {
    f32 f = func_@A0@(s, *(s32*)(s + @N0@));
    W15Enemy_@SELF@* r = func_@A1@(D_@A2@, 0, 0);
    if (r) {
        C_@A4@ m(f);
        r->v119(&m);
    }
}
