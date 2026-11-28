#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_0028DF20(s32);
extern void* D_00873164;
extern s32 D_008813B8[4];
extern s32 D_008813BC[4];
struct S25D { char pad[8]; void* m; };
static inline void mid(S25D* t) { if (t) { void* x = t->m; if (x) func_000D6BF0(x); } }
static inline void dd(S25D* t) { if (t) mid(t); func_000D6BF0(t); }
extern "C" void func_0028D4E0() {
    S25D* p = (S25D*)D_00873164;
    if (p) {
        if (p) {
            dd(p);
        }
        D_00873164 = 0;
    }
    func_0028DF20(D_008813B8[0]);
    func_0028DF20(D_008813BC[0]);
}
