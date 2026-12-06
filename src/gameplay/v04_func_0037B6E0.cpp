#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* d);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
struct CMessage {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CMessage() { unk0 = 0; }
    virtual ~CMessage() {}
};
struct Message_MsgGetPosition : CMessage {
    CVector* out;
    Message_MsgGetPosition(CVector* v) : out(v) {}
    virtual ~Message_MsgGetPosition() {}
};
struct UnkVirt_0037B6E0 {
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
    virtual s32 v63(Message_MsgGetPosition* q);
};
struct UnkVirt_0037B6E0b {
    long use_count_;
    long weak_count_;
    virtual ~UnkVirt_0037B6E0b();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    UnkVirt_0037B6E0b* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->use_count_++; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SP {
    void* px;
    SC pn;
    SP(const SPD& r) : px(r.px), pn(r.pn) {}
};
struct Snd { char pad[0x20]; char q[0x40]; s32 played; };
extern "C" s32 D_00872F48;
extern "C" Snd* D_008733D0;
extern "C" char D_007ECCF0[];
extern "C" UnkVirt_0037B6E0* func_001ED790(s32 m, s32 a, s32 b);
extern "C" s32 func_001ED750(s32 m, s32 a, s32 b);
extern "C" SPD Message_MsgDead_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void* q, void* d, s32 n, s32 k, SP p);
extern "C" void func_0037B6E0() {
    CVector pos;
    Message_MsgGetPosition q(&pos);
    s32 hit = 0;
    if (func_001ED790(D_00872F48, 0, 1)->v63(&q)) {
        if (pos.y < -25.0f) hit = 1;
    }
    if (func_001ED790(D_00872F48, 1, 1)->v63(&q)) {
        if (pos.y < -25.0f) hit = 1;
    }
    if (hit) {
        InvokeTargetByIdWithFileLine(D_008733D0->q, D_007ECCF0, 0x431, func_001ED750(D_00872F48, 0, 1), Message_MsgDead_MakeSharedPtr());
        InvokeTargetByIdWithFileLine(D_008733D0->q, D_007ECCF0, 0x432, func_001ED750(D_00872F48, 1, 1), Message_MsgDead_MakeSharedPtr());
        D_008733D0->played = 1;
    }
}
