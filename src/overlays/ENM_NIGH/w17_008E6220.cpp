/* w17: ENM_NIGH 0x008E6220, 212 bytes. Message handler: for message kind 1 and an active handler, cache its state, set flags and a 0.5 value, request mode 7 and blend with 1.0 for states 7 and 8 (else the sdata default), then set two more fields and call a helper; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870468;
extern "C" s32 func_0039CC40(u8* p);
extern "C" void func_0039C140(u8* p, s32 a);
extern "C" void func_0039C9E0(u8* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_008DF9D0(u8* self);
struct W17Msg { u8 pad[0x10]; s32 kind; };
extern "C" void func_008E6220(u8* self, W17Msg* msg) {
    if (msg->kind == 1) {
        f32 f = D_00870468;
        if (*(u8**)(self + 0x594) != 0) {
            if (func_0039CC40(*(u8**)(self + 0x594)) != 0) {
                if (func_0039CC40(*(u8**)(self + 0x594)) != 0) {
                    *(s32*)(self + 0xB94) = func_0039CC40(*(u8**)(self + 0x594));
                }
                *(f32*)(self + 0xBAC) = 0.5f;
                func_0039C140(*(u8**)(self + 0x594), 7);
                *(s32*)(self + 0xBF0) = 1;
                if ((u32)(*(s32*)(self + 0xB94) - 7) < 2) f = 1.0f;
                func_0039C9E0(*(u8**)(self + 0x594), 0, 1, 0, f);
            }
        }
        *(s32*)(self + 0xBE8) = 1;
        *(s32*)(self + 0xC80) = 0;
        func_008DF9D0(self);
    }
}
