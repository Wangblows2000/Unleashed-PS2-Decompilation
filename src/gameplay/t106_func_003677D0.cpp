#include "common.h"
extern "C" void* D_0087F7B0[];
extern "C" s32 D_007605FC[];
extern "C" s32 D_00760600[];
extern "C" s32 D_00760614[];
extern "C" s32 D_00760618[];
extern "C" s32 func_003770A0(void*);
extern "C" void func_00368010(void*, s32, s32, s32, s32);
struct Tbl36 { char pad[0x34C4]; s32 t[1][8]; };
extern "C" Tbl36* func_00420340();
static inline s32 get36(void* self, s32 n, s32 k, s32 a, s32 b) {
    if (n < D_007605FC[0] || n > D_00760600[0]) return 0;
    if (k < D_00760614[0] || k > D_00760618[0]) return 0;
    func_00368010(self, n, k, a, b);
    return func_00420340()->t[n][k];
}
extern "C" s32 func_003677D0(void* self, s32 k, s32 a, s32 b) {
    s32 n = func_003770A0(D_0087F7B0[0]);
    switch (k) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return get36(self, n, k, a, b);
    default:
        return get36(self, n, k, 0xFF, 0xFF);
    }
}
