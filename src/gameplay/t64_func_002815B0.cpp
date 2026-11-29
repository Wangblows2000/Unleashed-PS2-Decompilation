#include "common.h"
struct P2 { f32 x, y; };
struct Src { char pad[0x10]; P2 p; P2 get() const { return p; } };
struct B { char pad[0x38]; P2 pos; char pad2[0x74 - 0x40]; u32 flags; Src* src; char pad3[0x140 - 0x7C]; s32 mode; };
struct A { char pad[0xC]; B* b; void* h; };
extern "C" void func_002826D0(f32* out, void* h, s32 k);
extern "C" P2 func_0028F7F0(f32 u, f32 v);
extern "C" P2 func_002815B0(A* a) {
    B* b = a->b;
    if (b->flags & 0x10) {
        P2 t;
        t = b->src->get();
        return t;
    }
    if (b->mode != 0) {
        return b->pos;
    }
    f32 u;
    f32 v;
    func_002826D0(&u, a->h, 4);
    func_002826D0(&v, a->h, 5);
    return func_0028F7F0(u, v);
}
