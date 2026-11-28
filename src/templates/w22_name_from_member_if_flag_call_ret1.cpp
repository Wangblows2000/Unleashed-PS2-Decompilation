// Family template: if (!this->wN1) return 0; if (!func_@A3@(this)) return 0; if (!this->ptrN0) return 0; C_@A2@ t = func_@A0@(this->ptrN0); func_@A1@(msg->unk10, t); return 1.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    u32 unk0[3];
    virtual ~C_@A2@() {}
    virtual void unk_v1();
};
struct W22Msg_@SELF@ { u8 unk0[0x10]; void* unk10; };
extern "C" C_@A2@ func_@A0@(void* p);
extern "C" C_@A2@ func_@A1@(void* dst, const C_@A2@& src);
extern "C" s32 func_@A3@(void* self);
extern "C" s32 func_@SELF@(u8* self, W22Msg_@SELF@* msg) {
    if (!*(u32*)(self + @N1@)) return 0;
    if (!func_@A3@(self)) return 0;
    if (!*(void**)(self + @N0@)) return 0;
    C_@A2@ t = func_@A0@(*(void**)(self + @N0@));
    func_@A1@(msg->unk10, t);
    return 1;
}
