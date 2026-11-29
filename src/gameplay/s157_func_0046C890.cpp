#include "common.h"
extern "C" char D_007FCD50[];
extern "C" char D_007FCBC0[];
extern "C" char D_007FCE20[];
extern "C" char D_007FCE30[];
extern "C" char D_007FCE40[];
extern "C" char D_007FCE50[];
extern "C" char D_007FCE60[];
extern "C" char D_007FCE70[];
extern "C" char D_007FCE80[];
extern "C" s32 func_00681230(void* d, void* f);
extern "C" s32 func_00217530(void* a, void* b, void* c);
extern "C" void* func_00364F90();
extern "C" void func_00365470(void* a, int b);
extern "C" void func_004691A0(void* a);
extern "C" void func_00468EE0(void* a);
struct S2 {
    char p0[0x2C];
    unsigned char a0:1, a1:1, a2:1, a3:1, a4:1, a5:1, a6:1, a7:1;
    unsigned char c0:1, c1:1, c2:1, c3:1, c4:1, c5:1, c6:1, c7:1;
    char p1[0x78 - 0x2E];
    int cnt;
    char p2[0x3EC - 0x7C];
    char sub[4];
};
static inline bool Any(S2* s) { if (s->a6 || s->a2 || s->a3 || s->a4 || s->a5) return true; return false; }
extern "C" void func_0046C890(S2* self) {
    if (Any(self)) {
        char buf[0x20];
        func_00681230(buf, D_007FCD50);
        char* tab[9] = { D_007FCBC0, D_007FCE20, D_007FCE30, D_007FCE40, D_007FCE50, D_007FCE60, D_007FCE70, D_007FCE80, 0 };
        int i = 0;
        goto test;
        body:
        if (func_00217530(self->sub, buf, tab[i])) {
            if (self->c3) {
                if (--self->cnt <= 0) {
                    if (self->a6) func_00365470(func_00364F90(), 5);
                    else if (self->a3) func_00365470(func_00364F90(), 9);
                    else if (self->a2) func_004691A0(self);
                    else if (self->a4) func_00365470(func_00364F90(), 0x1F);
                    else if (self->a5) func_00365470(func_00364F90(), 0x1E);
                    func_00468EE0(self);
                    self->cnt = 0;
                }
            } else {
                self->c3 = 1;
                self->cnt = 2;
            }
        }
        i++;
        test:
        if (tab[i]) goto body;
    }
}
