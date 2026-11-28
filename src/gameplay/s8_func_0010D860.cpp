#include "common.h"
struct S { char pad[0x8A]; short h; char pad2[4]; int k; };
extern "C" int func_0010D860(S* s) {
    if (s->h == 0) return 0;
    switch (s->k) {
    case 1: case 2: case 3: case 0x82: case 0x65: case 0x66:
        return 1;
    default:
        return 0;
    }
}
