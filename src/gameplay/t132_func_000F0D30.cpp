#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 func_00115EA0(void*, s32);
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D470(void*);
extern "C" s32 func_000EB880(void*);
extern "C" void func_000FD460(void*, s32, s32, s32, s32);
struct E { char pad[0x2C]; s32 id; s32 kind; };
struct O { char pad[0x48]; s32 type; char p2[0x20C - 0x4C]; s32 tbl[(0x5B0 - 0x20C) / 4]; char sub[0x6FC - 0x5B0]; E ents[3]; char p3[0x7A0 - 0x798]; s32 cur; };
extern "C" s32 func_000F0D30(O* self, s32 idx, s32 id, s32 force) {
    s32 kind;
    s32 r;
    s32 sel;
    self->cur = idx;
    kind = func_00115EA0(self->sub, id);
    if (kind == 9) return 0;
    r = 0xBB0;
    switch (self->type) {
    case 0xB: r = id + 0xB62; break;
    case 0xC: r = id + 0xB70; break;
    case 0xF: r = id + 0xB85; break;
    case 0x15: r = id + 0xB92; break;
    case 0x16: r = id + 0xBA4; break;
    case 0x1F: r = id + 0xBB0; break;
    case 0x20: r = id + 0xBC2; break;
    case 0x21: r = id + 0xBD4; break;
    case 0x23: r = id + 0xBE0; break;
    case 0x29: r = id + 0xBED; break;
    case 0x2A: r = id + 0xBFF; break;
    case 0x33: r = id + 0xC32; break;
    case 0x34: r = id + 0xC45; break;
    case 0x3D: r = id + 0xC56; break;
    case 0x3E: r = id + 0xC66; break;
    case 0x41: r = id + 0xC78; break;
    case 0x47: r = id + 0xC85; break;
    case 0x6F: r = id + 0xCB9; break;
    case 0x79: r = id + 0xCE9; break;
    case 0x7A: r = id + 0xCFC; break;
    case 0x7D: r = id + 0xD0F; break;
    case 0x83: r = id + 0xD24; break;
    case 0x8D: r = id + 0xD41; break;
    case 0x8E: r = id + 0xD5A; break;
    case 0x91: r = id + 0xD73; break;
    case 0x97: r = id + 0xD88; break;
    case 0x98: r = id + 0xD9F; break;
    case 0x9B: r = id + 0xDC8; break;
    case 0xA1: r = id + 0xDDD; break;
    case 0xA2: r = id + 0xDF5; break;
    case 0xAB: r = id + 0xE17; break;
    case 0xAC: r = id + 0xE31; break;
    case 0x4B: r = id + 0xCA5; break;
    }
    s32 t[3] = {6, 7, 8};
    sel = idx;
    if (func_0010D300(D_0087F7B0) && !func_0010D470(D_0087F7B0)) sel = 0;
    self->ents[idx].id = id;
    self->ents[idx].kind = kind;
    if (func_000EB880(D_0087F7B0) != 0) {
        func_000FD460(&self->ents[idx], r, t[sel], 1, 0);
        return 1;
    }
    if (self->tbl[self->ents[idx].kind] != 0 || force != 0) {
        func_000FD460(&self->ents[idx], r, t[sel], 1, 0);
        return 1;
    }
    return 0;
}
