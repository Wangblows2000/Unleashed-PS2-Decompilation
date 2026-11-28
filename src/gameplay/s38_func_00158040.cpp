#include "common.h"
class K38 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(); char pad[0xC]; u8* data; };
extern "C" s32 func_001199F0(void* a, s32 b, void* c, u32 d);
extern "C" s32 func_00119170(void* a, s32 b, void* c);
extern "C" s32 func_00119030(void* a, s32 b);
extern "C" s32 func_0011AB80(void* a, void* b);
extern "C" char D_007AC900[];
extern "C" s32 func_00158040(void* a) {
    K38* o = 0;
    if (func_001199F0(a, 1, &o, 0x80000002) < 0) return -1;
    s32 idx;
    s32 val;
    func_00119170(a, 2, &idx);
    func_00119170(a, 3, &val);
    s32 i = idx;
    if (i < 0 || i >= o->v4()) return func_0011AB80(a, D_007AC900);
    *(u8*)(i + (s32)o->data) = (u8)val;
    func_00119030(a, 3);
    return 1;
}
