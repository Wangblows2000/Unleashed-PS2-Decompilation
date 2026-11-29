/* t10: ENM_NIGH 0x008EA160, 84 bytes. Count the lifetime at +0x624 down by the scaled frame time and flag the object for removal when it runs out; roles TENTATIVE. */
#include "common.h"
extern "C" f32 func_001EC4E0(f32 s);
extern "C" void func_008EA160(u8* o) {
    *(f32*)(o + 0x624) = *(f32*)(o + 0x624) - func_001EC4E0(1.0f);
    if (*(f32*)(o + 0x624) <= 0.0f) {
        *(u16*)(o + 4) |= 1;
    }
}
