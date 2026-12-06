/* w17: ENM_NIGH 0x008D9030, 168 bytes. Scale two owner members by a table value selected by a flag, advance a timer and call a helper when it exceeds a limit; roles TENTATIVE. */
#include "common.h"
extern "C" u8* D_008732BC;
extern "C" u8* func_002ED320();
extern "C" void func_008D4330(u8* o, s32 a, s32 b, f32 f);
extern "C" void CStateRunning_vfunc01_ENM_NIGH(u8* self, u8* o) {
    f32 k;
    if (*(s32*)(o + 0x9E8) != 1) {
        k = *(f32*)(func_002ED320() + 0x1C);
    } else {
        k = *(f32*)(func_002ED320() + 0x8C);
    }
    *(f32*)(o + 0xCC0) = *(f32*)(o + 0xCE0) * k;
    *(f32*)(o + 0xCC8) = *(f32*)(o + 0xCE8) * k;
    *(f32*)(self + 4) += *(f32*)(o + 0xA54);
    if (*(f32*)(o + 0x9F4) < *(f32*)(self + 4)) {
        func_008D4330(o, 0xE, 6, *(f32*)(*(u8**)(D_008732BC + 0x40) + 0x64));
    }
}
