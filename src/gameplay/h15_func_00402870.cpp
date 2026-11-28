#include "common.h"
struct H15Self402870 {
    char pad[0x1A4];
    s32 f1A4;
    s32 f1A8;
};
struct H15P402870 {
    char pad[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
};
extern "C" s32 func_0010BB70(void*);
extern "C" s32 func_00402870(H15Self402870* a0, H15P402870* a1) {
    if (a1->f10 == a0->f1A4) {
        if (a1->f14 == a0->f1A8) {
            a1->f18 = func_0010BB70((char*)a0 + 0x20);
        }
    }
    return 1;
}
