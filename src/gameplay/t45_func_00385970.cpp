#include "common.h"
struct S385970 { char pad[0x5C]; s32 a; s32 b; f32 c; };
struct O385970 { char pad[0xA14]; s32 f14; char pad2[0xA34 - 0xA18]; s32 f34; s32 f38; char pad3[0xB24 - 0xA3C]; s32 id;
    void SetA14(s32 v) { f14 = v; } };
extern "C" O385970* func_00164070(S385970* s);
extern "C" void func_0037E600(O385970* o, int v);
extern "C" void func_00380570(O385970* o, int v, int w);
extern "C" void func_00385970(S385970* s) {
    O385970* o = func_00164070(s);
    s->a = 0;
    s->b = 0;
    s->c = 2.0f;
    o->f38 = 1;
    func_0037E600(o, 0);
    o->f14 = 1;
    if (o->id != -1) {
        o->f34 = 0;
        func_00380570(o, 0x23FAE, 1);
    }
}
