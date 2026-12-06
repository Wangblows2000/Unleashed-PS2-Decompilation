#include "common.h"
class UnkVirt_0015CE10 {
public:
    virtual void v0(); virtual void v1(); virtual s32 v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual s32 v6(); virtual s32 v7();
};
extern "C" s32 sq_getinstanceup(void* o, s32 i, UnkVirt_0015CE10** out, u32 w);
extern "C" s32 sq_throwerror(void* o, char* s);
extern "C" void func_00116CB0(void* o, s32 v);
extern "C" void func_00116BF0(void* o);
extern char D_007ACE00[];
extern char D_007ACE20[];
extern "C" s32 _stream_flush(void* o) {
    UnkVirt_0015CE10* x = 0;
    if (sq_getinstanceup(o, 1, &x, 0x80000000) < 0) return sq_throwerror(o, D_007ACE00);
    if (!x->v6()) return sq_throwerror(o, D_007ACE20);
    if (!x->v2()) { func_00116CB0(o, 1); return 1; }
    func_00116BF0(o);
    return 1;
}
/* _stream_flush was func_0015CE10 (address 0x0015CE10); evidence: analysis/naming/names.csv */
