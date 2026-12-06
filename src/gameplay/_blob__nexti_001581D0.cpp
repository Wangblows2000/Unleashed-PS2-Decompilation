#include "common.h"
class K38 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(); char pad[0xC]; u8* data; };
extern "C" s32 sq_getinstanceup(void* a, s32 b, void* c, u32 d);
extern "C" s32 sq_getinteger(void* a, s32 b, void* c);
extern "C" s32 func_00119080(void* a, s32 b);
extern "C" s32 func_00116CB0(void* a, s32 b);
extern "C" s32 func_00116BF0(void* a);
extern "C" s32 sq_throwerror(void* a, void* b);
extern "C" char D_007AC920[];
extern "C" s32 _blob__nexti(void* a) {
    K38* o = 0;
    if (sq_getinstanceup(a, 1, &o, 0x80000002) < 0) return -1;
    if (func_00119080(a, 2) == 0x01000001) {
        func_00116CB0(a, 0);
        return 1;
    }
    s32 idx;
    if (sq_getinteger(a, 2, &idx) >= 0) {
        s32 n = idx + 1;
        if (n < o->v4()) { func_00116CB0(a, n); return 1; }
        func_00116BF0(a);
        return 1;
    }
    return sq_throwerror(a, D_007AC920);
}
/* _blob__nexti was func_001581D0 (address 0x001581D0); evidence: analysis/naming/names.csv */
