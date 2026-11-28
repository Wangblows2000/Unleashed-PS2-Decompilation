#include "common.h"
struct S { s8 b0; s8 b1; char p0[2]; char* p4; void* p8; char pc[0x1C]; s32 i28; };
extern "C" s32 func_000D4EC0(void* g, s32 a, char** out);
extern "C" s32 func_00681890(char* a, const char* b);
extern char D_007A8E28[];
extern char D_007A8E30[];
extern void* D_00872C6C;
extern "C" void func_000FD190(S* s);
extern "C" u8 func_000FD750(S* s, void* a, char* b, s32 c, const char* d);
extern "C" u8 func_000FD610(S* s) {
    if (s->b1 == 0) return 1;
    if (s->b1 == 2) return 1;
    s32 r = func_000D4EC0(D_00872C6C, s->i28, &s->p4);
    if (r == 0) return 0;
    s->i28 = -1;
    if (r < 0) {
        func_000FD190(s);
        return 1;
    }
    char buf[5];
    buf[0] = s->p4[0];
    buf[1] = s->p4[1];
    buf[2] = s->p4[2];
    buf[3] = s->p4[3];
    buf[4] = 0;
    if (func_00681890(buf, D_007A8E28)) {
        func_000FD190(s);
        return 1;
    }
    s32 q = func_000FD750(s, s->p8, s->p4, 0, D_007A8E30);
    if (!q) {
        func_000FD190(s);
        return 1;
    }
    s->b1 = 2;
    return 1;
}
