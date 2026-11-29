#include "common.h"
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_008D4C70(u8* self) {
    u8* p = *(u8**)(self + 0x594);
    f32 v = *(f32*)(p + 0x110);
    return v / func_0039C0D0(p);
}
