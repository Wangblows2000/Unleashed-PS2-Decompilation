#include "common.h"
extern "C" bool func_00420280(void* a, s32 k, u16 v) {
    u16 tab[4] = {96, 48, 36, 36};
    bool r = false;
    switch (k) {
    case 0:
    case 1:
    case 2:
    case 3:
        r = (v >= 0 && v < tab[k]);
        break;
    }
    return r;
}
