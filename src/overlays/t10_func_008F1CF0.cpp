/* t10: ENM_NIGH 0x008F1CF0, 76 bytes. Apply one of two manager speed values (selected by the mode at +0xA00) to the owner; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_002EE230();
extern "C" void func_00278A30(u8* o, f32 v);
extern "C" void func_008F1CF0(u8* o) {
    f32 v;
    if (*(s32*)(o + 0xA00) == 0) {
        v = *(f32*)(func_002EE230() + 0x24);
    } else {
        v = *(f32*)(func_002EE230() + 0x28);
    }
    func_00278A30(o, v);
}
