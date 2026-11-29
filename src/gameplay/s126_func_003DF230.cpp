#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Q { int a; int b; int flags; };
extern S509 D_00874C40;
extern W19B D_008914A0;
extern S509* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00873578;
extern "C" void* func_00364F90();
extern "C" int func_003653E0(void*);
extern "C" int func_003654E0(void*);
extern "C" void func_00365470(void*, int);
extern "C" void func_003DF510(void*);
extern "C" void func_003DF610(void*);
extern "C" void func_003DF580(void*);
extern "C" void func_003DF680(void*);
extern "C" void func_000E1670(S509*);
extern "C" void func_000E16E0();
extern "C" Q* func_000E1830(S509*, int);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_003DF230(void* t) {
    if (func_003653E0(func_00364F90()) == 1) {
        int x = func_003654E0(func_00364F90());
        switch (x) {
        case 0x20:
            func_003DF510(t);
            func_00365470(func_00364F90(), 0x5D);
            break;
        case 0x21:
            func_003DF610(t);
            func_00365470(func_00364F90(), 0x5D);
            break;
        }
        if (D_00873578) {
            if (!D_00872CC0) {
                if (!D_00872C34) {
                    func_000E1670(&D_00874C40);
                    func_00539F80(&D_00874C40, func_000E16E0, &D_008914A0);
                    D_00872C34 = 1;
                }
                D_00872CC0 = &D_00874C40;
            }
            Q* p = func_000E1830(D_00872CC0, 0);
            if (p->flags & 8) func_003DF510(t);
            if (p->flags & 4) func_003DF610(t);
        }
        func_003DF580(t);
        func_003DF680(t);
    }
}
