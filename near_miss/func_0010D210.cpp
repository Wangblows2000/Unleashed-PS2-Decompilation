// near miss: 29/59 (b44), flag gets sltu not branch; load/store scheduling differs
#include "common.h"
struct Ent {
    s32 a;
    s32 b;
};
extern "C" Ent D_007A94E0[];
struct Obj {
    s32 id;
    s32 b;
    s32 a;
    char padC[0x8];
    s32 flag;
    s32 kind;
};
static inline s32 Hund(s32 a) {
    if (a / 100 == 0) {
        return 0;
    }
    return 1;
}
extern "C" void func_0010D210(Obj* o, s32 id) {
    o->id = id;
    o->b = D_007A94E0[id].b;
    o->a = D_007A94E0[o->id].a;
    s32 f = 0;
    if (o->a / 100 != 0) f = 1;
    o->flag = f;
    if (id == 0x58) {
        o->flag = 0;
    }
    switch (o->a % 10) {
    default:
    case 0:
    case 1:
        o->kind = 0;
        break;
    case 2:
        o->kind = 1;
        break;
    case 3:
        o->kind = 2;
        break;
    case 4:
        o->kind = 3;
        break;
    case 5:
        o->kind = 4;
        break;
    case 6:
        o->kind = 5;
        break;
    }
}
