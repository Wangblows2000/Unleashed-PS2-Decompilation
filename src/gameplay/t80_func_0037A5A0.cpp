#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct CMessage {
    int a; char pad[8];
    CMessage() : a(0) {}
    virtual ~CMessage() {}
};
struct Message_MsgGetPosition : CMessage {
    CVector* p;
    Message_MsgGetPosition(CVector* q) : p(q) {}
    virtual ~Message_MsgGetPosition() {}
};
struct Message_MsgSetPosition : CMessage {
    CVector v;
    Message_MsgSetPosition(const CVector& o) : v(o) {}
    virtual ~Message_MsgSetPosition() {}
};
struct Message_MsgResetVelocity : CMessage {
    Message_MsgResetVelocity() {}
    virtual ~Message_MsgResetVelocity() {}
};
class UnkVirt_0037A5A0 {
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
    virtual void v45(const void* m);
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
    virtual void v63(const void* m);
    virtual void v64(const void* m);
    virtual void v65();
};
extern "C" UnkVirt_0037A5A0* func_0037AD40(void* s);
extern "C" UnkVirt_0037A5A0* func_0037AD50(void* s);
extern "C" void func_0037A5A0(char* self) {
    if (*(s32*)(self + 0x60) == 0) {
        CVector v;
        Message_MsgGetPosition m1(&v);
        func_0037AD40(self)->v63(&m1);
        Message_MsgSetPosition m2(v);
        func_0037AD50(self)->v64(&m2);
        Message_MsgResetVelocity m3;
        func_0037AD50(self)->v45(&m3);
        *(s32*)(self + 0x60) = 0;
    }
}
