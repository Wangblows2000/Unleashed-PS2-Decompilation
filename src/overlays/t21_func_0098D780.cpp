#include "common.h"
struct CVector_MORAY {
    u32 unk0[3];
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct M { u8 b[0x40]; };
struct G { s32 unk0; };
struct O { u8 p0[0x4D0]; u8 u4D0[0xC4]; void* u594; };
extern G* D_00873270;
extern "C" s32 D_009A3720[];
extern "C" u8 D_009A3A68[];
extern "C" void func_002C5000(G*, s32, void*, s32);
extern "C" s32 func_00681890(s32, void*);
extern "C" s32 func_0039CCF0(void*, s32, void*, void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" CVector_MORAY func_001F9D00(const M&);
extern "C" s32 func_002C5D30(void*, const CVector_MORAY&, f32, s32, s32);
extern "C" s32 func_0098D780(O* s, void* a, s32 flag, s32 id) {
    if (flag) {
        if (id == -1) return -1;
        func_002C5000(D_00873270, id, a, -1);
        return -1;
    }
    M q;
    s32 k;
    if (!(s->u594 != 0 && func_00681890(k = D_009A3720[0], D_009A3A68) && func_0039CCF0(s->u594, k, &q, s->u4D0))) {
        func_001FA490(&q, s->u4D0);
    }
    return func_002C5D30(a, func_001F9D00(q), 0.0f, 0, 0);
}
