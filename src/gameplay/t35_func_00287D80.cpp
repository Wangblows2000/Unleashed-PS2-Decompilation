#include "common.h"
struct T35_287D80b { s32 n; char pad[0x3C]; f32 v; };
struct T35_287D80 { char pad[0xC]; T35_287D80b* p; };
extern "C" f32 func_00287D80(T35_287D80* self) {
    T35_287D80b* p = self->p;
    if (p->n > 0) {
        return p->v;
    }
    return 1.3333f;
}
