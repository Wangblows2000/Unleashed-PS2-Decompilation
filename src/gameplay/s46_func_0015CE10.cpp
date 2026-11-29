#include "common.h"
class UnkVirt_0015CE10 {
public:
    virtual void v0(); virtual void v1(); virtual s32 v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual s32 v6(); virtual s32 v7();
};
extern "C" s32 func_001199F0(void* o, s32 i, UnkVirt_0015CE10** out, u32 w);
extern "C" s32 func_0011AB80(void* o, char* s);
extern "C" void func_00116CB0(void* o, s32 v);
extern "C" void func_00116BF0(void* o);
extern char D_007ACE00[];
extern char D_007ACE20[];
extern "C" s32 func_0015CE10(void* o) {
    UnkVirt_0015CE10* x = 0;
    if (func_001199F0(o, 1, &x, 0x80000000) < 0) return func_0011AB80(o, D_007ACE00);
    if (!x->v6()) return func_0011AB80(o, D_007ACE20);
    if (!x->v2()) { func_00116CB0(o, 1); return 1; }
    func_00116BF0(o);
    return 1;
}
