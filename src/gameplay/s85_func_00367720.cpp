#include "common.h"
extern "C" s32 D_007605FC[];
extern "C" s32 D_00760600[];
extern "C" s32 D_00760614[];
extern "C" s32 D_00760618[];
extern "C" char* func_00420340();
extern "C" void func_00368010();
extern "C" s32 func_00367720(void* self, s32 a, s32 b) {
    if (a < D_007605FC[0] || D_00760600[0] < a) return 0;
    if (b < D_00760614[0] || D_00760618[0] < b) return 0;
    func_00368010();
    return *(s32*)(func_00420340() + a * 32 + b * 4 + 0x34C4);
}
