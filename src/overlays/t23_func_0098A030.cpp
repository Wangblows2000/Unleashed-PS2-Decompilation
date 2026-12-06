#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_DRAGOON {
public:
    f32 x, y, z;
    CVector_DRAGOON(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_DRAGOON(const CVector_DRAGOON& o) { func_001F9760(this, &o); }
    virtual ~CVector_DRAGOON() {}
};
class CMessage_DRAGOON {
public:
    s32 u0; char pad[8];
    CMessage_DRAGOON(s32 t) : u0(t) {}
    virtual ~CMessage_DRAGOON() {}
};
class Message_MsgSetPosition_DRAGOON : public CMessage_DRAGOON {
public:
    CVector_DRAGOON v;
    Message_MsgSetPosition_DRAGOON(const CVector_DRAGOON& p) : CMessage_DRAGOON(0), v(p) {}
    virtual ~Message_MsgSetPosition_DRAGOON() {}
};
class UnkVirt_0098A030 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(CMessage_DRAGOON* e);
};
struct S {
    u8 p0[0x998]; void* u998; u8 p1[0x9B4 - 0x99C]; void* u9B4; u8 p2[0xBA4 - 0x9B8]; f32 uBA4;
    u8 p3[0xBE4 - 0xBA8]; f32 uBE4; u8 p4[4]; f32 uBEC; u8 p5[0xE74 - 0xBF0]; s32 uE74;
    u8 p6[0x1044 - 0xE78]; f32 u1044;
};
extern s32 D_00872F48;
extern "C" void func_002485E0(void*, s32, s32);
extern "C" void func_002510B0(void*, s32, f32);
extern "C" void func_00251170(void*);
extern "C" void func_009860B0(S*, s32);
extern "C" void func_00989770(S*, s32);
extern "C" void func_00994690(void*, s32, f32);
extern "C" UnkVirt_0098A030* func_001ED790(s32, s32, s32);
extern "C" bool func_0098A030(S* s) {
    if (s->uBA4 + s->uBE4 < s->u1044) {
        func_002485E0(s->u9B4, 1, 1);
        func_002510B0(s->u9B4, 1, 0.0f);
        func_00251170(s->u9B4);
        return false;
    }
    func_002485E0(s->u9B4, 0, 2);
    func_002510B0(s->u9B4, 1, s->uBEC);
    s->uE74 = 0;
    func_009860B0(s, 0xB0);
    func_009860B0(s, 0xC0);
    func_00989770(s, 4);
    func_00994690(s->u998, 2, 0.0f);
    func_00989770(s, 7);
    CVector_DRAGOON v(0.0f, s->u1044, 0.0f);
    UnkVirt_0098A030* o = func_001ED790(D_00872F48, 0, 0);
    Message_MsgSetPosition_DRAGOON e(v);
    o->v64(&e);
    return true;
}
