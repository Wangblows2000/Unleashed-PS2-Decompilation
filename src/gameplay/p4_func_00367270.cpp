#include "common.h"
extern "C" s32 D_00760554[];
extern "C" s32 D_00760558[];
extern "C" char* func_00420340();
extern "C" s32 func_0036C2E0(void* self);
inline s32 p4Get367270(s32 i, s32 a) {
    if (i < 0 || i > 6) return 0;
    if (a < D_00760554[0] || D_00760558[0] < a) return 0;
    return *(s32*)(func_00420340() + i * 44 + a * 4 + 0x3EA8);
}
extern "C" s32 func_00367270(void* self, s32 a) {
    s32 i = func_0036C2E0(self);
    switch (i) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return p4Get367270(i, a);
    }
    return 0;
}
