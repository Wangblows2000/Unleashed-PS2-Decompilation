// compare id, store call result via ptr member
// Names unknown.
#include "common.h"
struct R { u8 p[0x50]; int w50; };
struct M { u8 p[0x10]; int* w10; };
extern "C" R* func_001F8060(void* o);
extern "C" int func_0010BB70(void* p);
extern s32 D_0087F7BC[];
extern "C" int func_004D7E10(u8* o, M* m) {
    int w = func_001F8060(o)->w50;
    int g = *(int*)D_0087F7BC;
    if (w != g) return 0;
    *m->w10 = func_0010BB70(o + 0x20);
    return 1;
}
