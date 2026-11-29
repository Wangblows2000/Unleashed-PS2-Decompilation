#include "common.h"
struct SA { s32 v[0xD8]; };
struct SB { s8 v[0x1C]; };
struct SC { s8 v[0x200]; };
struct SD { s32 v[0x80]; };
struct St { SA a; SB b; SC c; SD d; };
struct O {
    char pad0[0x274];
    u16 h274;
    u16 h276;
    char pad278[0x2A8 - 0x278];
    St cur;
    St save;
};
extern "C" void func_001EF120(O* o) {
    o->h276 = o->h274;
    o->save.a = o->cur.a;
    o->save.b = o->cur.b;
    o->save.c = o->cur.c;
    o->save.d = o->cur.d;
}
