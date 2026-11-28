/* w22: ENM_DAY 0x008EBB70. If the member at +0xD0 is set, builds the 16-byte name-like class from it and assigns it to msg->unk10; returns 1, else 0. Roles TENTATIVE. */
#include "common.h"
struct C_008621F8 {
    u32 unk0[3];
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
struct W22Msg { u8 unk0[0x10]; void* unk10; };
extern "C" C_008621F8 func_00214E20(void* p);
extern "C" C_008621F8 func_008CF260(void* dst, const C_008621F8& src);
extern "C" s32 func_008EBB70(u8* self, W22Msg* msg) {
    if (!*(void**)(self + 0xD0)) return 0;
    C_008621F8 t = func_00214E20(*(void**)(self + 0xD0));
    func_008CF260(msg->unk10, t);
    return 1;
}
