// Family template: `if (use_index) return e[i].v; return e[cur].v;` for an array of 12-byte entries at
// +N0 and a current-index word at +N1 (written with byte offsets because the layout is unknown).
// No relocations; field meanings unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_ENT12
#define DEF_W12_ENT12
struct W12Ent12 { u32 v; u32 unk4; u32 unk8; };
#endif
#ifndef DEF_W12_SELENT_@N0@
#define DEF_W12_SELENT_@N0@
struct W12SelEnt_@N0@ { u8 unk0[@N0@]; W12Ent12 e[1]; };
#endif
extern "C" u32 func_@SELF@(W12SelEnt_@N0@* self, s32 i, s32 use_index) {
    if (use_index) return self->e[i].v;
    return self->e[*(s32*)((u8*)self + @N1@)].v;
}
