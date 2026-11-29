#include "common.h"
struct R { f32 a; int b; u8 c; void* d; int e; int f; int g; };
extern "C" int func_00681890(void*, void*);
extern "C" char D_007F8EF8[];
extern "C" char D_00764820[];
extern "C" char D_007F8F08[];
extern "C" char D_00764830[];
extern "C" char D_007F8F18[];
extern "C" char D_00764840[];
extern "C" char D_007F8F28[];
extern "C" char D_00764850[];
extern "C" void func_0042C320(R* r, void* n) {
    if (func_00681890(n, D_007F8EF8) == 0) {
        r->a = *(f32*)D_00764820; r->b = *(int*)(D_00764820 + 0xC); r->c = 1; r->d = D_00764820; r->e = 1; r->f = 0; r->g = 0;
    }     else if (func_00681890(n, D_007F8F08) == 0) {
        r->a = *(f32*)D_00764830; r->b = *(int*)(D_00764830 + 0xC); r->c = 1; r->d = D_00764830; r->e = 1; r->f = 0; r->g = 0;
    }     else if (func_00681890(n, D_007F8F18) == 0) {
        r->a = *(f32*)D_00764840; r->b = *(int*)(D_00764840 + 0xC); r->c = 1; r->d = D_00764840; r->e = 1; r->f = 0; r->g = 0;
    }     else if (func_00681890(n, D_007F8F28) == 0) {
        r->a = *(f32*)D_00764850; r->b = *(int*)(D_00764850 + 0xC); r->c = 1; r->d = D_00764850; r->e = 1; r->f = 0; r->g = 0;
    }
}
