#include "common.h"
struct CVector_LANCER;
extern "C" void func_001F94C0(CVector_LANCER*);
extern "C" void func_001F9760(CVector_LANCER*, const CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() { func_001F94C0(this); }
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
class CMessage_LANCER { public: s32 a; char pad[8]; CMessage_LANCER() : a(0) {} virtual ~CMessage_LANCER() {} };
class Message_MsgGetGroundInfo_LANCER : public CMessage_LANCER { public: CVector_LANCER m; s32 u20; u8 flag; Message_MsgGetGroundInfo_LANCER() {} virtual ~Message_MsgGetGroundInfo_LANCER() {} };
class Message_MsgSetPosition_LANCER : public CMessage_LANCER { public: CVector_LANCER v; Message_MsgSetPosition_LANCER(const CVector_LANCER& o) : v(o) {} virtual ~Message_MsgSetPosition_LANCER() {} };
class UnkVirt_0098CA10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(CMessage_LANCER*);
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(CMessage_LANCER*);
    u8 p20[0xD4 - 0x20]; f32 uD4;
};
struct U_0098CA10 { u8 u0[0x524]; f32 u524; };
struct T_0098CA10 { u8 u0[0x120]; s32 u120; };
extern "C" UnkVirt_0098CA10* D_00872F48;
extern "C" UnkVirt_0098CA10* func_001ED790(void*, s32, s32);
extern "C" U_0098CA10* func_00164070(T_0098CA10*);
extern "C" void func_0098CA10(T_0098CA10* t, CVector_LANCER* out) {
    U_0098CA10* u = func_00164070(t);
    Message_MsgGetGroundInfo_LANCER q;
    func_001ED790(D_00872F48, 0, 0)->v50(&q);
    if (!q.flag) {
        f32 y = D_00872F48->uD4;
        out->y = y;
        f32 lim = 10.0f + u->u524;
        if (y > lim) out->y = lim;
        Message_MsgSetPosition_LANCER m2(*out);
        func_001ED790(D_00872F48, 0, 0)->v64(&m2);
    } else {
        t->u120 = 0;
    }
}
