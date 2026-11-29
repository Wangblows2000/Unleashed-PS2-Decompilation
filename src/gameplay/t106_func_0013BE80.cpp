#include "common.h"
extern "C" char D_007AB9C0[];
extern "C" char D_007AB9E0[];
struct T13BE80 {
    char pad0[0xC];
    s32 line;
    char pad10[0x14 - 0x10];
    s32 pos;
    char pad18[0x24 - 0x18];
    s32 (*read)(void*);
    void* rh;
    u8 ch;
    char pad2D[0x40 - 0x2D];
    void (*err)(void*, const char*);
    void* eh;
};
static inline void next(T13BE80* s) {
    s32 c = s->read(s->rh);
    if (c > 0xFF) s->err(s->eh, D_007AB9C0);
    if (c != 0) s->ch = c; else s->ch = 0;
    s->pos++;
}
extern "C" void func_0013BE80(T13BE80* s) {
    bool done = false;
    while (!done) {
        switch (s->ch) {
        case '*':
            next(s);
            if (s->ch == '/') {
                done = true;
                next(s);
            }
            break;
        case '\n':
            s->line++;
            next(s);
            break;
        case 0:
            s->err(s->eh, D_007AB9E0);
        default:
            next(s);
            break;
        }
    }
}
