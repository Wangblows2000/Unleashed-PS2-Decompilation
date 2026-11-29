#include "common.h"
struct Ent { s32 v; char pad[0x10]; };
struct Tbl { char pad[0x419C]; Ent e[1][30]; };
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" Tbl* func_00420340();
extern "C" s32 func_00365570(void* self, s32 i, s32 j) {
    if (i < D_0076062C[0] || i > D_00760630[0]) return 0;
    if (j < 0 || j > 29) return 0;
    return func_00420340()->e[i][j].v;
}
