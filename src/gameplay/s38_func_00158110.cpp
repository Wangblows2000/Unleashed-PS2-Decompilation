#include "common.h"
class K38 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(); char pad[0xC]; u8* data; };
extern "C" s32 sq_getinstanceup(void* a, s32 b, void* c, u32 d);
extern "C" s32 sq_getinteger(void* a, s32 b, void* c);
extern "C" s32 func_00116CB0(void* a, s32 b);
extern "C" s32 sq_throwerror(void* a, void* b);
extern "C" char D_007AC900[];
extern "C" s32 _blob__get(void* a) {
    K38* o = 0;
    if (sq_getinstanceup(a, 1, &o, 0x80000002) < 0) return -1;
    s32 idx;
    sq_getinteger(a, 2, &idx);
    s32 i = idx;
    if (i < 0 || i >= o->v4()) return sq_throwerror(a, D_007AC900);
    func_00116CB0(a, *(u8*)(i + (s32)o->data));
    return 1;
}
/* _blob__get was func_00158110 (address 0x00158110); evidence: analysis/naming/names.csv */
