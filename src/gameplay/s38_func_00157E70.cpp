#include "common.h"
class K38 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(); char pad[0xC]; u8* data; };
extern "C" s32 sq_getinstanceup(void* a, s32 b, void* c, u32 d);
extern "C" s32 func_00157E70(void* a) {
    K38* o = 0;
    if (sq_getinstanceup(a, 1, &o, 0x80000002) < 0) return -1;
    s32 r = o->v4() % 4;
    s32 cnt = (o->v4() - r) >> 2;
    u8* d = o->data;
    for (s32 i = 0; i < cnt; i++) {
        u32* p = (u32*)(d + i * 4);
        u32 x = *p;
        *p = ((x & 0xFF000000) >> 24) | ((x & 0xFF0000) >> 8) | ((x & 0xFF00) << 8) | ((x & 0xFF) << 24);
    }
    return 0;
}
