#include "common.h"
struct S { char pad[0x37C]; char* m; };
struct L { char b[0x40]; };
extern "C" void* func_0016C030(void*);
extern "C" s32 func_0016EEE0(void*);
extern "C" s32 func_0016EF10(void*);
extern "C" s32 func_00191E10(void*);
extern "C" void func_001EF2E0(L*, void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9580(L*, void*, s32, s32);
extern "C" void func_0017AB60(S* s) {
    if (func_0016EEE0(func_0016C030(s)) == 0) {
        if (func_0016EF10(func_0016C030(s)) != 0) {
            if (func_00191E10(func_0016C030(s)) != 0) {
                if (s->m != 0) {
                    L l;
                    func_001EF2E0(&l, s);
                    char* q = s->m;
                    if (q) q += 0x1D0;
                    func_000D9530(q);
                    func_000D9580(&l, s->m, 0x103, 0);
                }
            }
        }
    }
}
