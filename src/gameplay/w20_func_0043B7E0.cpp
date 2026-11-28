// -O0. Copy constructor shape: copies three words and a byte, then calls func_000DB420 on a 16-byte stack temporary and the members at +0x10; the temporary gets vptr D_0084A2C0 at +0xC.
// Names unknown.
#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_000DB420(void* t, void* a, void* b);
struct O { int a, b, c; u8 d; u8 p[3]; u8 x10[16]; };
extern "C" void func_0043B7E0(O* o, O* s) {
    u32 t[4];
    o->a = s->a;
    o->b = s->b;
    o->c = s->c;
    o->d = s->d;
    func_000DB420(t, o->x10, s->x10);
    t[3] = (u32)D_0084A2C0;
}
