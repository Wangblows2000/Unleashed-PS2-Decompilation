#include "common.h"
class UnkVirt_0015CCB0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual s32 v3(); virtual void v4(); virtual s32 v5(); virtual s32 v6();
};
extern "C" s32 sq_getinstanceup(void* o, s32 i, UnkVirt_0015CCB0** out, u32 w);
extern "C" s32 sq_throwerror(void* o, char* s);
extern "C" void func_00116CB0(void* o, s32 v);
extern char D_007ACE00[];
extern char D_007ACE20[];
extern "C" s32 _stream_tell(void* o) {
    UnkVirt_0015CCB0* x = 0;
    if (sq_getinstanceup(o, 1, &x, 0x80000000) < 0) return sq_throwerror(o, D_007ACE00);
    if (!x->v6()) return sq_throwerror(o, D_007ACE20);
    func_00116CB0(o, x->v3());
    return 1;
}
/* _stream_tell was func_0015CCB0 (address 0x0015CCB0); evidence: analysis/naming/names.csv */
