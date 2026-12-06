#include "common.h"
extern "C" s32 D_0089C914[];
extern "C" s32 D_0089C960[];
extern "C" s32 D_0089C95C[];
extern "C" s32 D_0089C91C[];
extern "C" s32 D_0089C69C[];
extern "C" void func_00520A90(s32);
extern "C" void func_00520B00(s32, s32);
extern "C" void func_00536940(void);
extern "C" void func_00523BC0(void) {
    if (D_0089C960[0] != D_0089C914[0]) {
        func_00520A90(D_0089C914[0]);
        D_0089C960[0] = D_0089C914[0];
    }
    if (D_0089C914[0] == 0) {
        s32 prev = D_0089C95C[0];
        s32 cur = D_0089C91C[0];
        if (prev != cur) {
            func_00520B00(cur, prev);
            D_0089C95C[0] = D_0089C91C[0];
        }
    }
    if (D_0089C69C[0] != 0) {
        func_00536940();
        D_0089C69C[0] = 0;
    }
}
