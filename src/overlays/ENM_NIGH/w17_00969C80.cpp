/* w17: ENM_NIGH 0x00969C80, 212 bytes. Set a flag and a default float, call a helper on the member at +0x594, then adjust by id: ids 0x15, 0x16, 0x19 clear the flag, ids 0xD-0x10 set the float to a global, id 0xC sets it to 1.0; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870654;
extern "C" void func_0039C140(void* p, s32 a);
extern "C" void func_00969C80(u8* self, s32 id) {
    *(s32*)(self + 0xA3C) = 1;
    *(f32*)(self + 0xACC) = 0.5f;
    func_0039C140(*(void**)(self + 0x594), 7);
    switch (id) {
    case 0xC:
        *(f32*)(self + 0xACC) = 1.0f;
        break;
    case 0xD:
        *(f32*)(self + 0xACC) = D_00870654;
        break;
    case 0xE:
        *(f32*)(self + 0xACC) = D_00870654;
        break;
    case 0xF:
        *(f32*)(self + 0xACC) = D_00870654;
        break;
    case 0x10:
        *(f32*)(self + 0xACC) = D_00870654;
        break;
    case 0x15:
        *(s32*)(self + 0xA3C) = 0;
        break;
    case 0x16:
        *(s32*)(self + 0xA3C) = 0;
        break;
    case 0x19:
        *(s32*)(self + 0xA3C) = 0;
        break;
    }
}
