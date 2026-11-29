#include "common.h"
struct T62S4EC;
typedef void (T62S4EC::*T62PM4EC)();
struct T62S4EC {
    char pad0[0x6B0];
    char m6B0[0x7B8 - 0x6B0];
    T62PM4EC pm7B8;
    T62PM4EC pm7C4;
};
extern "C" char D_00814410[];
extern "C" char D_00814420[];
extern "C" s32 func_002173B0(void* m, void* id);
extern "C" void func_002178B0(void* m, void* id);
extern "C" void func_004EC460(T62S4EC* s) {
    void* m = s->m6B0;
    if (func_002173B0(m, D_00814420)) {
        func_002178B0(m, D_00814410);
        func_002178B0(m, D_00814420);
        s->pm7B8 = s->pm7C4;
        s->pm7C4 = 0;
    }
}
