#include "common.h"
extern "C" s32 func_000E8910(void* s);
extern "C" f32 func_000D9150(void* s);
extern "C" f32 D_008709B0;
extern "C" f32 D_008709AC;
extern "C" f32 D_008709A8;
extern "C" f32 func_000EFE00(void* s) {
    if (func_000E8910(s) != 11) return func_000D9150(s);
    if (D_008709AC != D_008709B0) D_008709AC = D_008709B0;
    return D_008709A8;
}
