#include "common.h"
extern "C" int func_003E43A0(void*, int);
extern "C" void func_00681230(void*, void*, ...);
extern "C" void* func_00364F90();
extern "C" int func_00365720(void*, int, int);
extern "C" int func_003656C0(void*, int, int);
extern "C" int func_003DDA60(void*, int);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_00218A70(void*, void*, void*, int);
extern "C" u8 D_007F48A0[];
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F4968[];
extern "C" u8 D_007F4970[];
extern "C" u8 D_007F49B0[];
struct T { char pad0[0x4FC]; char sub[4]; char pad1[0x90C - 0x500]; int a90C; };
extern "C" void func_003DDB30(T* t, int flag) {
    char buf[0x20];
    int s1 = t->a90C;
    int s0 = 0;
    do {
        int s4 = func_003E43A0(t, s0);
        func_00681230(buf, D_007F48F0, D_007F48A0, s0 + 1);
        if (func_00365720(func_00364F90(), s1, s4) != 1) {
            s4 = func_003656C0(func_00364F90(), s1, s4);
        } else {
            s4 = func_003DDA60(t, s0);
        }
        if (flag) {
            if (!func_00217440(t->sub, buf, D_007F4968)) {
                if (!func_00217440(t->sub, buf, D_007F4970)) {
                    func_00218A70(t->sub, buf, D_007F49B0, s4 + 1);
                }
            }
        } else {
            func_00218A70(t->sub, buf, D_007F49B0, s4 + 1);
        }
        s0++;
    } while (s0 < 4u);
}
