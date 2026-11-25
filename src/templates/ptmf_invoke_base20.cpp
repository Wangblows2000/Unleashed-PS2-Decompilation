// Family template: invoke a stored pointer-to-member (12-byte MW PMF at +4) on an object reached by
// static_cast from an interface at +0x20 of the target class; flag at +0x10 forces a "handled" result of 1.
// Delegate/handler template instance; real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_PTMF_INVOKE_BASE20
#define DEF_PTMF_INVOKE_BASE20
struct UnkBase20 { u8 unk0[0x20]; };
struct UnkIface { s32 unk0; };
struct UnkTarget : UnkBase20, UnkIface { s32 Handle(s32 arg); };
typedef s32 (UnkTarget::*UnkHandler)(s32);
struct UnkDelegate {
    u32 unk0;
    UnkHandler unk4;
    u8 unk10;
};
#endif
extern "C" s32 func_@SELF@(UnkDelegate* self, UnkIface* obj, s32 arg) {
    UnkTarget* target = static_cast<UnkTarget*>(obj);
    if (self->unk10) {
        (target->*self->unk4)(arg);
        return 1;
    }
    return (target->*self->unk4)(arg);
}
