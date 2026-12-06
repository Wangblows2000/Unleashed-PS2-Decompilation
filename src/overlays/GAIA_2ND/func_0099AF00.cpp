#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_GAIA_2ND {
    u32 unk0[3];
    CVector_GAIA_2ND(const char* s) { func_001F9760(this, s); }
    virtual ~CVector_GAIA_2ND() {}
    virtual void unk_v1();
};
struct O_B { u8 unk0[0x1c]; };
struct O : O_B {
    virtual void v0();
    virtual f32 v1();
    u8 unk20[0x500]; u8 unk520[0x80]; char unk5A0[16];
};
extern "C" void func_001F94D0(void*, f32);
extern "C" CVector_GAIA_2ND func_009967F0(void*, const CVector_GAIA_2ND&);
extern "C" void func_00278B40(O*, const CVector_GAIA_2ND&);
extern "C" void func_0099AF00(O* s) {
    f32 f = s->v1();
    CVector_GAIA_2ND t(s->unk5A0);
    func_001F94D0(&t, f);
    func_00278B40(s, func_009967F0(s->unk520, t));
}
