#include "common.h"
struct E { char pad[0x10]; f32 x, y, z; char pad2[0x30 - 0x1C]; };
struct V { E* data; s32 n; bool empty() { return n == 0; } s32 any() { return empty() == 0; } };
struct P { f32 x, y, z; s32 w; };
struct S { P p[2]; s32 cnt; };
extern "C" void func_003EDCE0(S* self);
extern "C" void func_003EDC10(S* self, s32 a, V* v) {
    func_003EDCE0(self);
    if (v->any()) {
        s32 n = v->n;
        for (s32 i = 0; i < n; i++) {
            E* e = &v->data[i];
            f32 x = e->x;
            f32 y = e->y;
            f32 z = e->z;
            if (-0.1f < y && y < 0.1f) {
                P* p = &self->p[self->cnt];
                p->x = x;
                p->y = y;
                p->z = z;
                if (++self->cnt >= 2) return;
            }
        }
    }
}
