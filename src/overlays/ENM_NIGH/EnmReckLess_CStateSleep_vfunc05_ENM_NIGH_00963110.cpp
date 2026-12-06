/* w17: ENM_NIGH 0x00963110, 136 bytes. Advance a timer member at +0x60 by a global rate times a helper value; once it passes the limit at +0x64, notify the owner's attached object and call a state helper; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_0087006C;
extern "C" u8 D_009816A0[];
extern "C" u8* func_00164070();
extern "C" f32* func_00164090(u8* self);
extern "C" void func_002F9510(void* a, void* b);
extern "C" void func_0095E930(u8* o, void* p);
extern "C" void EnmReckLess_CStateSleep_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    f32 t = *(f32*)(self + 0x60) + D_0087006C * *func_00164090(self);
    *(f32*)(self + 0x60) = t;
    if (t > *(f32*)(self + 0x64)) {
        if (*(void**)(o + 0x9E4)) func_002F9510(*(void**)(o + 0x9E4), o);
        func_0095E930(o, D_009816A0);
    }
}
