#include "common.h"
struct CVector_GAIA_2ND {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    ~CVector_GAIA_2ND() {}
};
struct CC_009853F0 : CVector_GAIA_2ND {
    CC_009853F0(void* a, const CVector_GAIA_2ND& b);
};
struct M { u8 b[0x40]; };
struct T { u8 p0[0xB70]; M unkB70[0x50]; u8 p1[0x5B94 - 0xB70 - 0x40 * 0x50]; s32 unk5B94; };
extern "C" CVector_GAIA_2ND func_001F9D00(M* m);
extern "C" void func_0098A690(T* s, void* x) {
    CVector_GAIA_2ND v = func_001F9D00(&s->unkB70[s->unk5B94]);
    CC_009853F0 t(x, v);
}
