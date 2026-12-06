#include "common.h"
extern "C" void func_001F94C0(void* v);
extern "C" void func_001F9760(void* v, const void* o);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class CMessage {
public:
    s32 m0;
    char pad4[8];
    CMessage() : m0(0) {}
    virtual ~CMessage() {}
};
class Message_MsgGetPosition : public CMessage {
public:
    CVector* p;
    Message_MsgGetPosition(CVector* q) : p(q) {}
    virtual ~Message_MsgGetPosition() {}
};
class Message_MsgSetPosition : public CMessage {
public:
    CVector v;
    Message_MsgSetPosition(const CVector& q) : v(q) {}
    virtual ~Message_MsgSetPosition() {}
};
class UnkVirt_00488830 {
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
    virtual void v63(CMessage* a);
    virtual void v64(CMessage* b);
};
extern "C" void* D_00872F48;
extern "C" UnkVirt_00488830* func_001ED790(void* p, s32 a, s32 b);
struct S { char pad0[0x2A4]; f32 a; char pad1[0x2B4 - 0x2A8]; f32 b; };
extern "C" void func_00488830(S* s) {
    CVector v;
    UnkVirt_00488830* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        Message_MsgGetPosition q(&v);
        o->v63(&q);
        v.y += s->a - s->b;
        Message_MsgSetPosition r(v);
        o->v64(&r);
    }
}
