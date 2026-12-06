#include "common.h"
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
class UnkVirt_00989420 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(CMessage_LANCER*);
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(CMessage_LANCER*);
};
extern "C" void* D_00872F48;
extern "C" UnkVirt_00989420* func_001ED790(void*, s32, s32);
struct Arg_00989420 { s32 v; };
extern "C" s32 func_00989420(void* s, Arg_00989420 a) {
    UnkVirt_00989420* o = func_001ED790(D_00872F48, 0, 0);
    if (!o) return 1;
    Message_MsgGetGroundInfo_LANCER q;
    o->v50(&q);
    if (!q.flag) return 0;
    C_0086DB00 c(1);
    o->v105(&c);
    return 1;
}
