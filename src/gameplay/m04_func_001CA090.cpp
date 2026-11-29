#include "common.h"
struct Obj1CA090 { char pad[0x3A4]; s32 a; s32 b; s32 c; s32 d; };
extern "C" s32 func_001CA800(Obj1CA090* o, s32 id);
extern "C" void func_001CA700(Obj1CA090* o, s32 id, s32 on);
extern "C" void func_001CA090(Obj1CA090* o, s32 mode) {
    if (!func_001CA800(o, o->a) || !func_001CA800(o, o->b) || !func_001CA800(o, o->c) || !func_001CA800(o, o->d)) return;
    {
        switch (mode) {
        case 0:
            func_001CA700(o, o->a, 1);
            func_001CA700(o, o->b, 0);
            func_001CA700(o, o->c, 0);
            func_001CA700(o, o->d, 1);
            break;
        case 1:
            func_001CA700(o, o->a, 0);
            func_001CA700(o, o->b, 1);
            func_001CA700(o, o->d, 1);
            break;
        case 3:
            func_001CA700(o, o->a, 0);
            func_001CA700(o, o->b, 0);
            func_001CA700(o, o->d, 0);
            break;
        }
    }
}
