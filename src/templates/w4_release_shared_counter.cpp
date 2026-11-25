// Family template: drop one reference held by this object: if the byte flag at this+@N0@ is set and the
// small-data counter D_@A0@ is positive, decrement it; when it reaches zero call func_@A3@(&D_@A2@)
// (release of a shared global object) and clear the small-data byte D_@A1@; then clear the flag.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4_RELEASE_SHARED_COUNTER_@A3@
#define DEF_W4_RELEASE_SHARED_COUNTER_@A3@
extern "C" void func_@A3@(void* obj);
#endif
extern s32 D_@A0@;
extern u8 D_@A1@;
extern u8 D_@A2@[];
struct W4RefHolder_@SELF@ {
    u8 unk0[@N0@];
    u8 unk_flag;
};
extern "C" void func_@SELF@(W4RefHolder_@SELF@* self) {
    if (self->unk_flag) {
        if (D_@A0@ > 0) {
            if (--D_@A0@ == 0) {
                func_@A3@(D_@A2@);
                D_@A1@ = 0;
            }
            self->unk_flag = 0;
        }
    }
}
