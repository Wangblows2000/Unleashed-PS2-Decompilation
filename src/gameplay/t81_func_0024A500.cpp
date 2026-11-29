#include "common.h"
struct Ent { s16 type; u8 p2[0x12]; s16 n14; u8 p16[0x40 - 0x16]; };
struct Res { u8 p0[0x10]; Ent* ents; u8 p14[0x48 - 0x14]; u8* tab48; };
struct O { u8 p0[0x560]; Res* res; u8 p564[0x2650 - 0x564]; Ent* cur; s32 u2654; s32 mode; s32 u265C; u8 b2660; u8 p2661[3]; u8* p2664; };
extern "C" void func_0024A500(O* o, s32 i) {
    Ent* e = &o->res->ents[i];
    if (e->type == 0) {
        o->cur = 0;
        o->mode = 0;
    } else {
        o->cur = e;
        switch (e->type) {
        default:
        case 0: o->mode = 0; break;
        case 1: o->mode = 2; break;
        case 2: o->mode = 1; break;
        case 3: o->mode = 3; break;
        case 4: o->mode = 4; break;
        case 5: o->mode = 8; break;
        case 9: o->mode = 0x10; break;
        case 10: o->mode = 0x20; break;
        case 7: o->mode = 0x41; break;
        case 6: o->mode = 0x82; break;
        case 8: o->mode = 0xC3; break;
        }
    }
    if (e->n14 > 0) {
        o->p2664 = o->res->tab48 + e->n14 * 8;
        o->b2660 = 1;
    } else {
        o->b2660 = 0;
        o->p2664 = 0;
    }
}
