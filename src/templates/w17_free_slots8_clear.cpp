// Family template: for 8 slots: free the pointer at self+0xC+4*i with func_@A0@ and clear it, and clear the word in
// the second 8-slot array that follows. TENTATIVE roles. 100 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
struct W17Slots_@SELF@ {
    u8 unk0[0xC];
    void* p[8];
    void* q[8];
};
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(W17Slots_@SELF@* o) {
    for (s32 i = 0; i < 8; i++) {
        if (o->p[i] != 0) {
            func_@A0@(o->p[i]);
            o->p[i] = 0;
        }
        o->q[i] = 0;
    }
}
