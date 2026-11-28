#include "common.h"
extern "C" u8* func_00420340(void);
extern "C" s32 func_003656C0(void* self, s32 a1, s32 a2) {
    u8* base = func_00420340();
    return *(s32*)(base + a1 * 600 + a2 * 20 + 0x41A8);
}
