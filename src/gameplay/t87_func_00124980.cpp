#include "common.h"
struct Ev { u32 w; u8 t; u8 e; u8 x; u8 c; };
extern "C" int func_00137050(void*);
extern "C" int func_00136F20(void*, int);
extern "C" void func_00138220(void*, Ev*);
inline void post(void* q, u8 t, u32 w, u8 e, u8 x, u8 c) {
    Ev ev;
    ev.t = t;
    ev.w = w;
    ev.e = e;
    ev.x = x;
    ev.c = c;
    func_00138220(q, &ev);
}
extern "C" void func_00124980(char* s, int key, int flag) {
    int c;
    switch (key) {
    case 0x122: c = 0x2D; break;
    case 0x121: c = 0x2B; break;
    case 0x13D: c = 0x2A; break;
    case 0x13E: c = 0x2F; break;
    case 0x13F: c = 0x25; break;
    default: c = 0; break;
    }
    if (flag) {
        int a = func_00137050(*(void**)(s + 4));
        int b = func_00137050(*(void**)(s + 4));
        int d = func_00137050(*(void**)(s + 4));
        int e = func_00136F20(*(void**)(s + 4), -1);
        post(*(void**)(s + 4), 0x22, (d << 16) | a, e, b, c);
    } else {
        int a = func_00137050(*(void**)(s + 4));
        int b = func_00137050(*(void**)(s + 4));
        int e = func_00136F20(*(void**)(s + 4), -1);
        post(*(void**)(s + 4), 0x23, b, e, a, c);
    }
}
