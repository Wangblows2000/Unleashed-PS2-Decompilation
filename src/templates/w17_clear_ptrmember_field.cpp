// Family template: *(u32*)(self->ptr@N0@ + @N1@) = 0. 12 bytes. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct W17Inner_@SELF@ {
    u8 unk0[@N1@];
    u32 unkF;
};
struct W17Obj_@SELF@ {
    u8 unk0[@N0@];
    W17Inner_@SELF@* unkP;
};
extern "C" void func_@SELF@(W17Obj_@SELF@* o) {
    o->unkP->unkF = 0;
}
