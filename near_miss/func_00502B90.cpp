// near miss: 56/59, first select gives beqz not beql (on?1:0 becomes sltu otherwise)
#include "common.h"

struct Src_00502B90 {
    u8 on;
    u8 pad[3];
    f32 f;
};

struct Dst_00502B90 {
    u8 a;
    u8 b;
    u8 pad[2];
    f32 f;
};

struct S_00502B90 {
    u8 pad0[0x270];
    u32 n;
    u32 n2;
    u8 pad278[4];
    Dst_00502B90* d;
    u8 used;
    u8 pad281[5];
    s8 active;
};

extern "C" void* Heap_Alloc(int, int, int, int);
extern "C" void func_00502D40(S_00502B90*);

extern "C" void func_00502B90(S_00502B90* s, Src_00502B90* src, u32 n) {
    if (s->active) {
        func_00502D40(s);
        if (n != 0) {
            s->n = n;
            s->n2 = n;
            s->used = 1;
            s->d = (Dst_00502B90*)Heap_Alloc(s->n << 3, 0, 0, 0);
            for (u32 i = 0; i < s->n; i++) {
                { s32 v = 0; if (src[i].on) v = 1; s->d[i].a = v; }
                s->d[i].b = src[i].on ? 0x7F : 0;
                s->d[i].f = src[i].f;
            }
        }
    }
}
