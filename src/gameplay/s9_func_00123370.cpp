#include "common.h"
class UnkVirt_00123370 {
public:
    virtual void v0(s32 f);
    s32 cnt;
    char pad[0x20 - 8];
    void* arg;
    void (*fn)(void*, s32);
    s32 x;
};
extern "C" void __dla__FPv_thunk(void* p, s32 x);
extern "C" void func_00123370(UnkVirt_00123370* t) {
    t->cnt++;
    if (t->fn) t->fn(t->arg, 0);
    if (--t->cnt == 0) {
        s32 x = t->x;
        t->v0(-1);
        __dla__FPv_thunk(t, x);
    }
}
