#include "common.h"
struct T62R367 { char pad[0x3EA8]; s32 tab[7][11]; };
extern "C" s32 D_00760554[];
extern "C" s32 D_00760558[];
extern "C" T62R367* func_00420340();
extern "C" s32 func_003671D0(void* self, s32 i, s32 j) {
    if (i < 0 || i > 6) return 0;
    if (j < D_00760554[0] || j > D_00760558[0]) return 0;
    return func_00420340()->tab[i][j];
}
