#include "common.h"
class UnkVirt_001443A0 { public: virtual void v0(); virtual void v1(); virtual void v2(void* ctx); };
struct Val { u32 a, b; };
struct Pair { Val a; Val b; };
struct Self {
    char pad0[4];
    u32 flags;
    char pad8[0x14 - 8];
    char* f14;
    UnkVirt_001443A0* f18;
    UnkVirt_001443A0* f1C;
    Pair* d20;
    u32 n24;
    u32 pad28;
    Pair* d2C;
    u32 n30;
    u32 pad34;
    Val* d38;
    u32 n3C;
    u32 pad40;
    Val v44;
};
extern "C" void func_00149B80(Val* v, void* ctx);
extern "C" void func_00149EA0(void* a, void* b);
extern "C" void func_00149E70(void* a, void* b);
extern "C" void SQClass_vfunc02(Self* s, void* ctx) {
    if (s->flags & 0x80000000) return;
    s->flags |= 0x80000000;
    s->f18->v2(ctx);
    if (s->f1C) s->f1C->v2(ctx);
    func_00149B80(&s->v44, ctx);
    u32 i;
    for (i = 0; i < s->n24; i++) {
        func_00149B80(&s->d20[i].a, ctx);
        func_00149B80(&s->d20[i].b, ctx);
    }
    for (i = 0; i < s->n30; i++) {
        func_00149B80(&s->d2C[i].a, ctx);
        func_00149B80(&s->d2C[i].b, ctx);
    }
    for (i = 0; i < s->n3C; i++) func_00149B80(&s->d38[i], ctx);
    func_00149EA0(s->f14 + 0x3C, s);
    func_00149E70(ctx, s);
}
/* SQClass_vfunc02 was func_001443A0 (address 0x001443A0); evidence: analysis/naming/names.csv */
