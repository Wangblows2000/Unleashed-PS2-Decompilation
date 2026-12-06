#include "common.h"
struct S { s8 b0; s8 b1; char p0[2]; char* p4; };
extern "C" void* func_000FE410();
extern "C" void HeapStack_Push(void* a);
extern "C" char* func_000D50D0(void* a, s32* out);
extern "C" void HeapStack_Pop();
extern "C" s32 func_00681890(char* a, const char* b);
extern char D_007A8E28[];
extern char D_007A8E30[];
extern "C" void func_000FD190(S* s);
extern "C" u8 func_000FD750(S* s, void* a, char* b, s32 c, const char* d);
extern "C" u8 func_000FD520(S* s, s32 a1, void* a2) {
    void* h = func_000FE410();
    s32 x;
    s->b0 = 1;
    HeapStack_Push(a2);
    s->p4 = func_000D50D0(h, &x);
    HeapStack_Pop();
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
    s32 q = func_000FD750(s, h, s->p4, x, D_007A8E30);
    if (!q) { func_000FD190(s); return 1; }
    s->b1 = 2;
    return 1;
}
