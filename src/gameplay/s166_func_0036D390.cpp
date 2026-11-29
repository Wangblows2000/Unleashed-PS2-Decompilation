#include "common.h"
struct G { char p[0x4198]; s32 v; };
extern "C" G* func_00420340();
extern "C" void func_0036D390(void* self, s32 i) {
    if (i < 0 || i > 3) return;
    func_00420340()->v = i;
}
