#include "common.h"
struct Hd { char pad[0x10]; s32 n; };
struct Dbl { Hd* h; s32 idx; char* buf[2]; };
extern "C" char* func_000D6550(s32 n, s32 a, s32 b, s32 c);
extern "C" void func_0039A1A0(char* r, void* b, void* a, f32 x);
extern "C" char* func_00440F50(Dbl* s, char* a, void* b, f32 x) {
    if (s->buf[0] == 0) {
        s32 n = s->h->n;
        char* m = func_000D6550(n * 2, 0, 0, 0);
        s->buf[0] = m;
        s->buf[1] = m + n;
    }
    s->idx ^= 1;
    char* r = s->buf[s->idx];
    func_0039A1A0(r, b, a + 0x1C, x);
    return r;
}
