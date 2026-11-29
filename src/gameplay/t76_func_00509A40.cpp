#include "common.h"
struct E { char pad[0x50]; };
struct L { s32 n; E* arr; };
struct S { char pad0[0xC]; s32 nC; char pad10[0x14 - 0x10]; L* p14; u32 n18; s32 n1C; s32* p20; };
extern "C" void func_00509B70(S* s);
extern "C" void func_00509F70(S* s, void* a);
extern "C" void* func_000D6BE0(u32 n);
extern "C" void* func_00528330(E* e);
extern "C" s32 func_000D6550(void* r, s32 a, s32 b, s32 c);
extern "C" u32 func_00528240(E* e);
extern "C" void func_00509A40(S* s, void* a) {
    func_00509B70(s);
    if (a != 0) {
        func_00509F70(s, a);
        s->nC = 1;
        s->n1C = s->p14->n;
        s->p20 = (s32*)func_000D6BE0(s->n1C << 2);
        for (s32 i = 0; i < s->n1C; i++) {
            E* e = &s->p14->arr[i];
            s->p20[i] = func_000D6550(func_00528330(e), 0, 0, 0);
            u32 m = func_00528240(e);
            if (s->n18 < m) s->n18 = m;
        }
    }
}
