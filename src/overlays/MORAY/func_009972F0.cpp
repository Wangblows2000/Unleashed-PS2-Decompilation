#include "common.h"
struct CVector_MORAY {
    u32 unk0[3];
    virtual ~CVector_MORAY() {}
    virtual void unk_v1();
};
struct G { s32 unk0; };
struct O { u8 unk0[0xC0]; u8 unkC0[16]; };
extern G* D_00873270;
extern "C" void func_002C5000(G*, s32, void*, s32);
extern "C" CVector_MORAY func_001F9D00(const CVector_MORAY&);
extern "C" s32 func_002C5D30(void*, const CVector_MORAY&, f32, s32, s32);
extern "C" s32 func_009972F0(O* s, void* a, s32 flag, s32 id) {
    if (flag) {
        if (id == -1) return -1;
        func_002C5000(D_00873270, id, a, -1);
        return -1;
    }
    return func_002C5D30(a, func_001F9D00(*(CVector_MORAY*)s->unkC0), 0.0f, 0, 0);
}
