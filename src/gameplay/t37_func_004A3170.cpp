#include "common.h"
struct E { s32 used; s32 v; char data[0x38]; };
struct Row { E e[3]; };
struct Obj { char pad[0x264]; Row r[4]; };
extern "C" void func_000FD460(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void func_004A3170(Obj* self, s32 i, s32 j, s32 v, s32 w) {
    if (self->r[i].e[j].used == 0) {
        self->r[i].e[j].v = v;
        func_000FD460(self->r[i].e[j].data, w, 11, 0, 0);
        self->r[i].e[j].used = 1;
    }
}
