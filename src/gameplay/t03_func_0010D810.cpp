#include "common.h"
struct O { char pad[0x8A]; s16 h8A; char pad2[4]; s32 f90; };
extern "C" s32 func_0010D810(O* o) {
    if (o->h8A == 0) return 0;
    switch (o->f90) {
    case 0:
    case 0x64:
    case 0x67:
        return 1;
    }
    return 0;
}
