#include "common.h"
class UnkVirt_0015CD60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 v3(); virtual s32 v4(); virtual s32 v5(); virtual s32 v6();
};
extern "C" s32 func_001199F0(void* o, s32 i, UnkVirt_0015CD60** out, u32 w);
extern "C" s32 func_0011AB80(void* o, char* s);
extern "C" void func_00116CB0(void* o, s32 v);
extern char D_007ACE00[];
extern char D_007ACE20[];
extern "C" s32 func_0015CD60(void* o) {
    UnkVirt_0015CD60* x = 0;
    if (func_001199F0(o, 1, &x, 0x80000000) < 0) return func_0011AB80(o, D_007ACE00);
    if (!x->v6()) return func_0011AB80(o, D_007ACE20);
    func_00116CB0(o, x->v4());
    return 1;
}
