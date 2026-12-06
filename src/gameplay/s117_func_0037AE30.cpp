#include "common.h"
class UnkVirt_0037AE30 { public: char pad[0x1C];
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
    virtual int v61(void* a);
    virtual void v62();
    virtual void v63();
    virtual void v64();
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
    virtual void v94(void* a);
};
class CMessage { public: s32 a; char pad[8]; virtual ~CMessage() {} };
class Message_MsgIsDead : public CMessage { public: Message_MsgIsDead() { a = 0; } };
class Message_MsgIsSquat : public CMessage { public: u8 b; Message_MsgIsSquat() { a = 0; b = 0; } };
extern "C" UnkVirt_0037AE30* func_001ED790(void* g, int a, int b);
extern "C" void* D_00872F48;
struct S117K { char pad[0x5C]; s32 f5c; s32 f60; char pad2[4]; f32 f68; char pad3[4]; f32 f70; s32 f74; };
extern "C" s32 func_0037AE30(S117K* self, f32 dt) {
    if (self->f5c != 0) {
    if (self->f60 == 0) {
    Message_MsgIsDead q;
    s32 r = func_001ED790(D_00872F48, 0, 0)->v61(&q);
    if (r) {
        self->f60 = 1;
        return r;
    }
    Message_MsgIsSquat q2;
    func_001ED790(D_00872F48, 0, 1)->v94(&q2);
    if (q2.b == 1) {
        if (self->f68 < 0.9f) self->f68 = 0.9f;
    } else {
        self->f68 = self->f68 - dt;
    }
    if (self->f68 < 1.0f) {
        if (self->f70 <= 0.0f) {
            self->f70 = 96.0f;
            self->f74 = 5;
        }
    }
    if (self->f68 < 0.0f) {
        self->f68 = 0.0f;
        self->f5c = 0;
        return 1;
    }
    }
    }
    return 0;
}
