#include "common.h"
struct G { char p[0x35A4]; s32 v; };
extern "C" G* func_00420340();
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" void func_00368960(void* self, s32 i) {
    if (i < D_0076062C[0] || i > D_00760630[0]) return;
    func_00420340()->v = i;
}
