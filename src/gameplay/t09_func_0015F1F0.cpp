#include "common.h"
struct Ent { s32 id; char pad[0x30]; s32 key; char pad2[0xC]; f32 w; };
struct Rec { char pad[0xC]; s32 n; };
struct It { s32 a, b; };
struct Sys { char pad[0x150]; char tbl[0x98]; s32 on; char pad2[0x64]; It ab; Ent* cur; };
extern "C" Rec* func_00160AF0(void* t, s32 k);
extern "C" void func_0015F2B0(Sys* s, Ent* e, s32* a, s32* b);
extern "C" s32 func_00161750(Sys* s, s32 a, bool f, f32 w);
extern "C" void func_0015F1F0(Sys* s) {
    if (!s->on) return;
    Ent* e = s->cur;
    if (!e) return;
    Rec* r = func_00160AF0(s->tbl, e->key);
    bool f = (e->id != -1) ? false : !r->n;
    It it;
    func_0015F2B0(s, e, &it.a, &it.b);
    u8 ok = func_00161750(s, it.a, f, e->w);
    if (ok) {
        s32 bb = it.b;
        s32 aa = it.a;
        s->ab.a = aa;
        s->ab.b = bb;
        s->cur = e;
    }
}
