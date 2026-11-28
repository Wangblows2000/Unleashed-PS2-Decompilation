#include "common.h"
struct H15Src405AA0 {
    char pad[0xCC];
    s32 v[4];
};
struct H15Obj405AA0 {
    char pad[0x14];
    s32 out[4];
    H15Src405AA0* src;
};
extern "C" void func_00405AA0(H15Obj405AA0* a0, H15Src405AA0* a1) {
    a0->src = a1;
    s32 i = 0;
    do {
        a0->out[i] = a0->src->v[i];
        i++;
    } while (i < 4);
}
