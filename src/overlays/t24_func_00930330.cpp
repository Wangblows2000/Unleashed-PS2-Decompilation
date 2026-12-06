#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class CMessage_ENM_DAY {
public:
    s32 a;
    u8 pad4[8];
    virtual ~CMessage_ENM_DAY() {}
};
class Message_MsgIsSquat_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b;
    Message_MsgIsSquat_ENM_DAY() { a = 0; b = 0; }
    virtual ~Message_MsgIsSquat_ENM_DAY() {}
};
class Message_MsgIsBoost_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b;
    Message_MsgIsBoost_ENM_DAY() { a = 0; b = 0; }
    virtual ~Message_MsgIsBoost_ENM_DAY() {}
};
class Message_MsgGetHomingTargetID_ENM_DAY : public CMessage_ENM_DAY {
public:
    s32 x;
    u8 b;
    Message_MsgGetHomingTargetID_ENM_DAY() { a = 0; }
    virtual ~Message_MsgGetHomingTargetID_ENM_DAY() {}
};
class Message_MsgIsDrift_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b;
    Message_MsgIsDrift_ENM_DAY() { a = 0; b = 0; }
    virtual ~Message_MsgIsDrift_ENM_DAY() {}
};
class Message_MsgIsJump_ENM_DAY : public CMessage_ENM_DAY {
public:
    u8 b;
    Message_MsgIsJump_ENM_DAY() { a = 0; b = 0; }
    virtual ~Message_MsgIsJump_ENM_DAY() {}
};
class UnkVirt_00930330 {
public:
    u8 pad0[0x1C];
    virtual void v0(void* m);
    virtual void v1(void* m);
    virtual void v2(void* m);
    virtual void v3(void* m);
    virtual void v4(void* m);
    virtual void v5(void* m);
    virtual void v6(void* m);
    virtual void v7(void* m);
    virtual void v8(void* m);
    virtual void v9(void* m);
    virtual void v10(void* m);
    virtual void v11(void* m);
    virtual void v12(void* m);
    virtual void v13(void* m);
    virtual void v14(void* m);
    virtual void v15(void* m);
    virtual void v16(void* m);
    virtual void v17(void* m);
    virtual void v18(void* m);
    virtual void v19(void* m);
    virtual void v20(void* m);
    virtual void v21(void* m);
    virtual void v22(void* m);
    virtual void v23(void* m);
    virtual void v24(void* m);
    virtual void v25(void* m);
    virtual void v26(void* m);
    virtual void v27(void* m);
    virtual void v28(void* m);
    virtual void v29(void* m);
    virtual void v30(void* m);
    virtual void v31(void* m);
    virtual void v32(void* m);
    virtual void v33(void* m);
    virtual void v34(void* m);
    virtual void v35(void* m);
    virtual void v36(void* m);
    virtual void v37(void* m);
    virtual void v38(void* m);
    virtual void v39(void* m);
    virtual void v40(void* m);
    virtual void v41(void* m);
    virtual void v42(void* m);
    virtual void v43(void* m);
    virtual void v44(void* m);
    virtual void v45(void* m);
    virtual void v46(void* m);
    virtual void v47(void* m);
    virtual void v48(void* m);
    virtual void v49(void* m);
    virtual void v50(void* m);
    virtual void v51(void* m);
    virtual void v52(void* m);
    virtual void v53(void* m);
    virtual void v54(void* m);
    virtual void v55(void* m);
    virtual void v56(void* m);
    virtual void v57(void* m);
    virtual void v58(void* m);
    virtual void v59(void* m);
    virtual void v60(void* m);
    virtual void v61(void* m);
    virtual void v62(void* m);
    virtual void v63(void* m);
    virtual void v64(void* m);
    virtual void v65(void* m);
    virtual void v66(void* m);
    virtual void v67(void* m);
    virtual void v68(void* m);
    virtual void v69(void* m);
    virtual void v70(void* m);
    virtual void v71(void* m);
    virtual void v72(void* m);
    virtual void v73(void* m);
    virtual void v74(void* m);
    virtual void v75(void* m);
    virtual void v76(void* m);
    virtual void v77(void* m);
    virtual void v78(void* m);
    virtual void v79(void* m);
    virtual void v80(void* m);
    virtual void v81(void* m);
    virtual void v82(void* m);
    virtual void v83(void* m);
    virtual void v84(void* m);
    virtual void v85(void* m);
    virtual void v86(void* m);
    virtual void v87(void* m);
    virtual void v88(void* m);
    virtual void v89(void* m);
    virtual void v90(void* m);
    virtual void v91(void* m);
    virtual void v92(void* m);
    virtual void v93(void* m);
    virtual void v94(void* m);
};
struct Q930330 { f32 x, y, z, w; };
struct G930330 {
    u8 pad0[0xD0];
    u8 unkD0[0x110 - 0xD0];
    Q930330 unk110;
    u8 unk120[0x40];
};
struct O930330 {
    u8 pad0[0x70];
    u8 unk70[0xB0 - 0x70];
    u8 unkB0[0x10];
    Q930330 unkC0;
    s32 unkD0;
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
};
extern "C" G930330* D_00872F48;
extern "C" void func_001FA490(void* out, const void* in);
extern "C" CVector_ENM_DAY func_008CF260(void* a, void* b);
extern "C" UnkVirt_00930330* func_001ED790(G930330* g, s32 a, s32 b);
extern "C" void func_00930330(O930330* self) {
    func_001FA490(self->unk70, D_00872F48->unk120);
    func_008CF260(self->unkB0, D_00872F48->unkD0);
    self->unkC0 = D_00872F48->unk110;
    UnkVirt_00930330* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        Message_MsgIsSquat_ENM_DAY m1;
        o->v94(&m1);
        self->unkD0 = m1.b;
        Message_MsgIsBoost_ENM_DAY m2;
        o->v42(&m2);
        self->unkD4 = m2.b;
        Message_MsgGetHomingTargetID_ENM_DAY m3;
        o->v52(&m3);
        self->unkDC = m3.b;
        Message_MsgIsDrift_ENM_DAY m4;
        o->v60(&m4);
        self->unkD8 = m4.b;
        Message_MsgIsJump_ENM_DAY m5;
        o->v54(&m5);
        self->unkE0 = m5.b;
    }
}
