// Family template: lazily initialises a shared global object D_@A1@ (func_@A2@(obj), then func_@A4@(this, obj),
// guarded by the $gp byte D_@A3@), sets the byte flag at this+@N0@ and increments the global counter D_@A0@ the
// first time, then calls func_@A5@(this + @N1@, arg, obj). Acquire counterpart of w3_release_flag_counter.
// The obj pointer is taken into a local before the flag test (gives the hoisted lui/addiu). Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
extern s32 D_@A0@;
extern u8 D_@A1@[];
void func_@A2@(void* p);
extern u8 D_@A3@;
void func_@A4@(void* self, void* p);
void func_@A5@(void* a, void* b, void* c);
}
#ifndef DEF_W3_ACQUIRE_FLAG_COUNTER_@N0@
#define DEF_W3_ACQUIRE_FLAG_COUNTER_@N0@
struct UnkAcqHolder_@N0@ { u8 unk0[@N0@]; u8 flag; };
#endif
extern "C" void func_@SELF@(UnkAcqHolder_@N0@* self, void* arg) {
    if (!D_@A3@) {
        func_@A2@(D_@A1@);
        func_@A4@(self, D_@A1@);
        D_@A3@ = 1;
    }
    void* p = D_@A1@;
    if (!self->flag) {
        self->flag = 1;
        D_@A0@++;
    }
    func_@A5@((u8*)self + @N1@, arg, p);
}
