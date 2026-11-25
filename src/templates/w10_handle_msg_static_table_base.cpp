// Family template: variant of w10_handle_msg_static_table (flag at +@N0@, sub-handler at +@N1@) that falls back to
// the base-class handler func_@A6@(this, msg) instead of returning 0.
// Original description: message handler with a lazily built static table: on first call the table object D_@A1@ is
// cleared (func_@A2@, map clear-like) and filled by func_@A3@(this, &table), guarded by the byte D_@A0@ ($gp).
// Then the per-object flag is set once (counting objects in D_@A4@). A sub-handler embedded
// gets the message first (virtual slot 0); otherwise func_@A5@(&this->m20, msg, &table) dispatches it.
// Returns 1 if handled, else 0. Names and roles TENTATIVE (layout from the code).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_HANDLE_MSG_STATIC_TABLE
#define DEF_W10_HANDLE_MSG_STATIC_TABLE
struct W10HmTable {
    u32 unk0[4];
};
struct W10HmSub {
    virtual s32 Handle(void* msg);
};
#endif
struct W10HbObj_@SELF@ {
    u8 unk0[0x20];
#if @N0@ < @N1@
    u8 unk20[@N0@ - 0x20];
    u8 flag;
    u8 pad[@N1@ - @N0@ - 1];
    W10HmSub sub;
#else
    u8 unk20[@N1@ - 0x20];
    W10HmSub sub;
    u8 pad[@N0@ - @N1@ - 4];
    u8 flag;
#endif
};
extern "C" u8 D_@A0@;
extern "C" W10HmTable D_@A1@;
extern "C" s32 D_@A4@;
extern "C" void func_@A2@(W10HmTable* t);
extern "C" void func_@A3@(W10HbObj_@SELF@* self, W10HmTable* t);
extern "C" s32 func_@A5@(void* m, void* msg, W10HmTable* t);
extern "C" s32 func_@A6@(W10HbObj_@SELF@* self, void* msg);
extern "C" s32 func_@SELF@(W10HbObj_@SELF@* self, void* msg) {
    if (!D_@A0@) {
        func_@A2@(&D_@A1@);
        func_@A3@(self, &D_@A1@);
        D_@A0@ = 1;
    }
    W10HmTable* t = &D_@A1@;
    if (!self->flag) {
        self->flag = 1;
        D_@A4@++;
    }
    W10HmSub* sub = &self->sub;
    if (sub && sub->Handle(msg)) return 1;
    if (!func_@A5@(self->unk20, msg, t)) return func_@A6@(self, msg);
    return 1;
}
