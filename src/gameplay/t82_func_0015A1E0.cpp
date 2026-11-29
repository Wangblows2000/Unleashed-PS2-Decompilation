#include "common.h"
extern "C" char D_007ACCE0[];
extern "C" int func_0067DAE8(int);
extern "C" void func_00680D18(void*, int);
struct L_0015A1E0 { char pad[8]; s8* p; char pad2[0x2C - 0xC]; void* p2C; char** p30; };
extern "C" int func_0015A1E0(L_0015A1E0* l) {
    s8* p = l->p;
    if (*p == '\\') {
        l->p = ++p;
        switch (*p) {
        case 'v': l->p = p + 1; return '\v';
        case 'n': l->p = p + 1; return '\n';
        case 't': l->p = p + 1; return '\t';
        case 'r': l->p = p + 1; return '\r';
        case 'f': l->p = p + 1; return '\f';
        default: l->p = p + 1; return *p;
        }
    }
    if (!func_0067DAE8(*p)) {
        if (l->p30) *l->p30 = D_007ACCE0;
        func_00680D18(l->p2C, -1);
    }
    return *l->p++;
}
