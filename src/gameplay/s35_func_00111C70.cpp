#include "common.h"
extern "C" void func_00399CB0(void* a, void* b);
struct E111 { s32 w; f32 x, y, z; };
struct P111 { char pad[4]; s16 a; s16 b; };
extern "C" void func_00111C70(char* t, P111* p) {
    if (*(s32*)(t + 0x69C)) {
        E111* e;
        if (p == 0) e = (E111*)(t + 0x6B0);
        else if (p->a >= 0) e = (E111*)(*(char**)(t + 0x6C0) + (p->a << 4));
        else if (p->b >= 0) e = (E111*)(*(char**)(t + 0x6C0) + (p->b << 4));
        else e = (E111*)(t + 0x6B0);
        s32 w = e->w;
        *(s32*)(t + 0x6A0) = w;
        f32* c = (f32*)(t + 0x6A4);
        f32 k = 0.2f;
        c[0] = c[0] + k * (e->x - c[0]);
        c[1] = c[1] + k * (e->y - c[1]);
        c[2] = c[2] + k * (e->z - c[2]);
        if (*(void**)(t + 0x5C)) func_00399CB0(*(void**)(t + 0x5C), t + 0x2DC);
    }
}
