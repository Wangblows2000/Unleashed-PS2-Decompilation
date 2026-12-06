/* t12: ENM_NIGH 0x0090E510, 156 bytes. Damp the owner's X/Z velocity when +0xD90 is set; when ready, pick one of two follow-up actions by comparing +0x9E8 with the effect's progress; roles TENTATIVE. */
#include "common.h"
extern "C" u8 D_00978AC8[];
extern "C" u8 D_00978AD0[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_00909E80(u8* o);
extern "C" u32 func_003BFB10(void* p);
extern "C" void func_00909450(u8* o, void* a);
extern "C" void EnmBigMother_CStateDamage_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (*(s32*)(o + 0xD90) != 0) {
        *(f32*)(o + 0xD00) *= 0.9f;
        *(f32*)(o + 0xD08) *= 0.9f;
    }
    if (func_00909E80(o) != 0) {
        u32 v = func_003BFB10(*(void**)(o + 0xC60));
        if (v <= *(u32*)(o + 0x9E8)) func_00909450(o, D_00978AD0);
        else func_00909450(o, D_00978AC8);
    }
}
