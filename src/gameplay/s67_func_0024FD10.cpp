#include "common.h"
extern "C" int func_001EDBE0(int);
extern "C" int func_0010D300(void*);
extern "C" int func_0010D330(void*);
extern int D_00872F48;
extern int D_0087F7C4[];
extern int D_0087F7B0[];
extern "C" u8 func_0024FD10() {
    int r = func_001EDBE0(D_00872F48);
    if (D_0087F7C4[0] == 0) return 0;
    switch (D_0087F7B0[0]) {
    case '6':
        if (r == '#') return 0;
        break;
    case 'N':
        if (r == 'A') return 0;
        if (r == 'B') return 0;
        break;
    case 'T':
        if (r == 'D') return 0;
        if (r == 'Z') return 0;
        if (r == ']') return 0;
        if (r == 'a') return 0;
        break;
    }
    if (func_0010D300(D_0087F7B0)) return 0;
    u8 t = !func_0010D330(D_0087F7B0); return t;
}
