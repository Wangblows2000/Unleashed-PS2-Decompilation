// Family template: like w10_set_name_from_member, but returns 0 unless func_@A2@(this, msg) succeeds first.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct C_@A1@ {
    u32 unk0[3];
    C_@A1@(const char* s) { func_001F9760(this, s); }
    virtual ~C_@A1@() {}
    virtual void unk_v1();
};
struct W10SncMsg_@SELF@ {
    u8 unk0[0x10];
    void* unk10;
};
struct W10SncObj_@SELF@ {
    u8 unk0[@N0@];
    char name[16];
};
extern "C" s32 func_@A2@(W10SncObj_@SELF@* self, W10SncMsg_@SELF@* msg);
extern "C" C_@A1@ func_@A0@(void* dst, const C_@A1@& src);
extern "C" s32 func_@SELF@(W10SncObj_@SELF@* self, W10SncMsg_@SELF@* msg) {
    if (!func_@A2@(self, msg)) return 0;
    func_@A0@(msg->unk10, self->name);
    return 1;
}
