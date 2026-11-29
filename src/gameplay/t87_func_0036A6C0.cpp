#include "common.h"
struct G { char pad[0x3294]; u16 tab[8][3]; };
extern "C" G* func_00420340();
extern "C" bool func_0036A6C0(void* self, int a, int b) {
    bool r = false;
    switch (a) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (func_00420340()->tab[a][b] == 0xFFFF) r = true;
        break;
    case 12:
        if (func_00420340()->tab[0][0] >= 3) r = true;
        break;
    case 1:
        if (func_00420340()->tab[1][2] == 0xFFFF) r = true;
        break;
    case 9:
        if (func_00420340()->tab[7][2] == 2) r = true;
        break;
    case 10:
        if (func_00420340()->tab[7][2] >= 3) r = true;
        break;
    case 11:
        if (func_00420340()->tab[7][2] == 0xFFFF) r = true;
        break;
    }
    return r;
}
