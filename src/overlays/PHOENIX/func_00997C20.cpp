#include "common.h"
struct O { u8 unk0[0xA68]; f32 unkA68; u8 pad[0xB00 - 0xA6C]; u8 unkB00[16]; u8 unkB10[16]; };
struct CVector_PHOENIX { u32 unk0[3]; virtual ~CVector_PHOENIX() {} virtual void unk_v1(); };
extern "C" void func_0098BEF0(O*);
extern "C" CVector_PHOENIX func_00984190(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_00997C20(O* s) {
    func_0098BEF0(s);
    func_00984190(*(CVector_PHOENIX*)s->unkB10, *(CVector_PHOENIX*)s->unkB00);
    func_00984190(*(CVector_PHOENIX*)s->unkB10, func_001F93C0(*(CVector_PHOENIX*)s->unkB10));
    func_001F94D0(s->unkB10, s->unkA68);
}
