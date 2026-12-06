#include "common.h"
extern "C" char D_00897ED0[];
extern int D_00872F48;
extern u8 D_00872394;
extern "C" int FadeAdaptor_vfunc03(void*);
extern "C" void func_004691A0(void*);
extern "C" int func_001ED9C0(int);
extern "C" void func_00463370(int, int);
extern "C" void* func_00364F90();
extern "C" void func_00365470(void*, int);
extern "C" void func_00217220(void*);
extern "C" void func_00468EE0(void*);
struct Obj {
    char pad0[0x2C];
    u8 f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1;
    u8 h0:1, h1:1, h2:1, h3:1, h4:1, h5:1, h6:1, h7:1;
    char pad1[0x78 - 0x2E];
    int cnt;
};
extern "C" void func_0046C630(Obj* t) {
    if (FadeAdaptor_vfunc03(D_00897ED0)) {
        if (t->h3) {
            if (--t->cnt <= 0) {
                t->h2 = 0;
                t->h0 = 1;
                if (t->f2) func_004691A0(t);
                if (t->f4) {
                    func_00463370(func_001ED9C0(D_00872F48), 2);
                    func_00365470(func_00364F90(), 0x1F);
                }
                if (t->f5) {
                    func_00463370(func_001ED9C0(D_00872F48), 3);
                    func_00365470(func_00364F90(), 0x1E);
                }
                func_00217220((char*)t + 0x24C);
                func_00217220((char*)t + 0x430);
                func_00217220((char*)t + 0x3EC);
                if (D_00872394) func_00468EE0(t);
                t->cnt = 0;
            }
        } else {
            t->h3 = 1;
            t->cnt = 2;
        }
    }
}
