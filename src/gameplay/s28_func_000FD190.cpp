#include "common.h"
struct S {
    s8 b0; s8 b1; char p0[2];
    void* p4; void* p8; u8 bC; char pD[3];
    s32 i10; s32 i14; s32 i18; s32 i1C;
    void* p20; u8 b24; char p25[3];
    s32 i28;
};
extern "C" void func_000D6700(void* p);
extern "C" void func_00539630(void* p, void (*f)());
extern "C" void func_000FD0C0();
extern "C" void func_000FD190(S* s) {
    if (s->p4) {
        if (!s->b0) func_000D6700(s->p4);
    }
    if (s->p8) {
        if (s->bC) {
            if (s->p8) {
                func_000D6700(s->p8);
                s->p8 = 0;
            }
        }
    }
    if (s->p20) {
        if (s->b24) func_00539630(s->p20, func_000FD0C0);
    }
    s->b1 = 0;
    s->i28 = -1;
    s->p4 = 0;
    s->p8 = 0;
    s->i10 = -1;
    s->i14 = 0;
    s->i18 = 0;
    s->i1C = 0;
    s->p20 = 0;
    s->b24 = 0;
    s->bC = 0;
    s->b0 = 0;
}
