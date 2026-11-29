#include "common.h"
struct G { char p[0x5464]; s32 v; };
extern "C" G* func_00420340();
extern "C" void func_003684D0(void* self, s32 i) {
    if (i < 0 || i > 8) return;
    func_00420340()->v = i;
}
