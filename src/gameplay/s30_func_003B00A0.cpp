#include "common.h"
extern "C" char D_007F0E50[], D_007F0E40[];
extern "C" int func_00216E60(void* a);
extern "C" int func_00217440(void* a, void* b, void* c);
struct S { char pad[0x2C0]; char m[1]; };
extern "C" int func_003B00A0(S* s) {
    if (!func_00216E60(s->m)) return 0;
    char* arr[3] = { D_007F0E50, D_007F0E40, 0 };
    int i = 0;
    goto test;
body:
    if (!func_00217440(s->m, arr[i], 0)) return 1;
    i++;
test:
    if (arr[i]) goto body;
    return 0;
}
