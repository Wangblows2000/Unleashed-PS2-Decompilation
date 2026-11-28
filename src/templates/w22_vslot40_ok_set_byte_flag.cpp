// Family template: if (this->vslot40(msg->unkN0)) { *(u8*)msg->unk10 = 1; this->wN1 = 1; } else { *(u8*)msg->unk10 = 0; this->wN1 = 0; } return 1. (vptr at +0x1C)
// SYMBOL: func_@SELF@
#include "common.h"
struct W22Msg_@SELF@ { u8 unk0[0x10]; u8* unk10; u32 unk14; };
struct W22Base_@SELF@ { u8 unk0[0x1C]; };
struct W22V_@SELF@ : W22Base_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v35();
    virtual void unk_v36();
    virtual void unk_v37();
    virtual void unk_v38();
    virtual void unk_v39();
    virtual s32 unk_v40(u32 a);
    u8 unk20[@N0@ - 0x20];
    u32 unkN;
};
extern "C" s32 func_@SELF@(W22V_@SELF@* self, W22Msg_@SELF@* msg) {
    if (self->unk_v40(msg->unk14)) {
        *msg->unk10 = 1;
        self->unkN = 1;
    } else {
        *msg->unk10 = 0;
        self->unkN = 0;
    }
    return 1;
}
