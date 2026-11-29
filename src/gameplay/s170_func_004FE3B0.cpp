#include "common.h"
struct G { f32 a, b; char pad[0x18]; f32 c, d; };
extern "C" G D_00768820;
extern "C" void func_004FE3B0(char* p, int on) {
    u32 h = *(u16*)(p + 0x3C);
    char* q = p + 0x30;
    u64* r = (u64*)(q + 0xC0);
    G* g = &D_00768820;
    int t = h < 0x101;
    *(s16*)(p + 0x38) = on;
    if (on) {
        g->a = 0.00048828125f;
        g->b = 0.00048828125f;
        u16 w = *(u16*)(q + 0xA);
        g->c = (0.5f + (f32)w) / (w <= 0x200 ? 512.0f : 1024.0f);
        g->d = (0.25f + (f32)(h << t)) / 512.0f;
        *r = 0x60;
    } else {
        g->a = 0.0f;
        g->b = 0.0f;
        u16 w = *(u16*)(q + 0xA);
        g->c = (0.5f + (f32)w) / (w <= 0x200 ? 512.0f : 1024.0f);
        g->d = (0.5f + (f32)(h << t)) / 512.0f;
        *r = 0;
    }
}
