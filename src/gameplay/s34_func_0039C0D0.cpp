#include "common.h"
extern "C" char* func_0039CD70(void* a, s32 b);
extern "C" f32 func_0039C0D0(char* t) {
    s32 id = *(s32*)(t + 0x108);
    if (id == 0) return 100.0f;
    s32 a = *(s16*)(func_0039CD70(t, id) + 6);
    s32 b = *(s16*)(func_0039CD70(t, id) + 4);
    return (f32)(a - b);
}
