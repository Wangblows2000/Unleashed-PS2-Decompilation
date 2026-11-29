#include "common.h"
struct Sub14 { char p[8]; s32 v; char p2[8]; };
struct Sub0C { char p[8]; s32 v; };
struct Obj {
    char pad0[0x48];
    s32 vals[4];
    char pad58[0x88 - 0x58];
    s32 count;
    void* elems;
    char pad90[4];
    s32 mode;
};
extern "C" void func_0028A7D0(Obj* o) {
    int i, j;
    if (o->mode) {
        for (i = 0; i < o->count; i++)
            for (j = 0; j < 4; j++)
                ((Sub14*)o->elems)[i * 4 + j].v = o->vals[j];
    } else {
        for (i = 0; i < o->count; i++)
            for (j = 0; j < 4; j++)
                ((Sub0C*)o->elems)[i * 4 + j].v = o->vals[j];
    }
}
