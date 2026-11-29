#include "common.h"
extern "C" char D_007F0E50[], D_007F0E40[];
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" int func_002173B0(void* a, void* b);
extern "C" void func_00343AC0(void* p, f32 f);
extern "C" void func_003B0140(void* s);
struct S { char pad[0x264]; void* p; char pad2[0x2C0 - 0x268]; char m[1]; };
extern "C" void func_003B03D0(S* s) {
    char* arr[3] = { D_007F0E50, D_007F0E40, 0 };
    int i = 0;
    char* q;
    goto test;
body:
    if (!func_00217440(s->m, q, 0)) {
        if (func_002173B0(s->m, q)) {
            if (s->p) func_00343AC0(s->p, 1.0f);
            func_003B0140(s);
        }
    }
    i++;
test:
    q = arr[i];
    if (q) goto body;
}
