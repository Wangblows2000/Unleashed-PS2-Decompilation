#include "common.h"
struct It34C890 { char pad[0x18]; f32 f18; char pad1c[0x30 - 0x1C]; };
struct G34C890 { char pad[0x28]; It34C890* items; u32 n; };
struct O34C890 { char pad[0x10]; u32 n; G34C890* g; };
extern "C" f32 func_0034D140(It34C890* it);
extern "C" f32 func_0034C890(O34C890* self) {
    f32 mx = 0.0f;
    for (u32 i = 0; i < self->n; i++) {
        for (u32 j = 0; j < self->g[i].n; j++) {
            It34C890* it = &self->g[i].items[j];
            f32 v = it->f18 * func_0034D140(it);
            if (mx < v) mx = v;
        }
    }
    return mx;
}
