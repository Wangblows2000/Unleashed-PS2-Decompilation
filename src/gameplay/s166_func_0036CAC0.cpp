#include "common.h"
struct G { char p[0x30DC]; s32 v[110]; };
extern "C" G* func_00420340();
extern "C" s32 func_0036CAC0(void* self, u16 i) {
    if (i < 0 || i > 109) return 0; return func_00420340()->v[i];
}
