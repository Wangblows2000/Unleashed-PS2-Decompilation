// near miss: 10/38, frame 0x50 vs 0x60, s-register order, tag slot address
#include "common.h"
struct Str_000FE5C0 { u32 flags; u32 size; char* ptr; };
static inline char* str_data(Str_000FE5C0* s) { return (s->flags & 1) ? s->ptr : (char*)s + 1; }
struct It_000FE5C0 { char* p; It_000FE5C0(char* q) : p(q) {} };
struct Tag_000FE5C0 { Tag_000FE5C0() {} };
extern "C" void func_000DCE20(Str_000FE5C0* s, s32 pos, s32 n, const char* f, const char* l, Tag_000FE5C0 t);
extern "C" It_000FE5C0 func_000FE5C0(Str_000FE5C0* s, It_000FE5C0 p, char c) {
    const Tag_000FE5C0& t = Tag_000FE5C0();
    s32 pos = p.p - str_data(s);
    func_000DCE20(s, pos, 0, &c, &c + 1, t);
    return It_000FE5C0(str_data(s) + pos);
}
