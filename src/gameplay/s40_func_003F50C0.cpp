#include "common.h"
struct S { char pad[0x6C]; void* p; };
extern "C" char D_007F58A0[];
extern "C" char D_007F58A8[];
extern "C" char D_007F58B0[];
extern "C" int func_000FE040(char*, char*);
extern "C" void func_00345A40(void*, char*);
extern "C" void func_003432D0(void*);
extern "C" void func_003F50C0(S* s, char* n) {
    if (func_000FE040(n, D_007F58A0) < 0) return;
    if (func_000FE040(n, D_007F58A8) < 0) return;
    if (func_000FE040(n, D_007F58B0) < 0) return;
    func_00345A40(s->p, n);
    func_003432D0(s->p);
}
