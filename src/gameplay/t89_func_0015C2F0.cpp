#include "common.h"
class UnkVirt_0015C2F0 {
public:
    virtual s32 v0(s32 b, s32 n);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual s32 v4();
    virtual void v5();
    virtual s32 v6();
};
extern "C" s32 sq_getinstanceup(void*, s32, UnkVirt_0015C2F0**, u32);
extern "C" s32 sq_throwerror(void*, void*);
extern "C" void sq_getinteger(void*, s32, s32*);
extern "C" s32 func_0011B900(void*, s32);
extern "C" void* sqstd_createblob(void*, s32);
extern "C" void func_0067EB10(void*, s32, s32);
extern char D_007ACE00[];
extern char D_007ACE20[];
extern char D_007ACE40[];
extern "C" s32 _stream_readblob(void* L) {
    UnkVirt_0015C2F0* o = 0;
    s32 n;
    if (sq_getinstanceup(L, 1, &o, 0x80000000) < 0) return sq_throwerror(L, D_007ACE00);
    if (!o->v6()) return sq_throwerror(L, D_007ACE20);
    sq_getinteger(L, 2, &n);
    if (n > o->v4()) n = o->v4();
    s32 b = func_0011B900(L, n);
    s32 r = o->v0(b, n);
    if (r <= 0) return sq_throwerror(L, D_007ACE40);
    func_0067EB10(sqstd_createblob(L, r), b, r);
    return 1;
}
/* _stream_readblob was func_0015C2F0 (address 0x0015C2F0); evidence: analysis/naming/names.csv */
