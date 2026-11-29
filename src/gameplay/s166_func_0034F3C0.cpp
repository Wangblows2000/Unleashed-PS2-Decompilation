#include "common.h"
struct Tag { Tag() {} };
struct Sh { u8 l:1; u8 s:7; };
struct Str { union { u32 w; Sh b; }; u32 lsz; };
extern "C" void func_0034F530(Str* s, u32 pos, int n, u16* c, Tag* e, Tag t);
static inline u32 sz(Str* s) { if (s->w & 1) return s->lsz; return s->b.s; }
extern "C" void func_0034F3C0(Str* s, u16 c) {
    Tag t;
    u32 ch;
    *(u16*)&ch = c;
    func_0034F530(s, sz(s), 0, (u16*)&ch, &t, t);
}
