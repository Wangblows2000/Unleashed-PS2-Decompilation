#include "common.h"
struct O { u8 unk0[0xA68]; f32 unkA68; u8 pad[0xB00 - 0xA6C]; u8 unkB00[16]; u8 unkB10[16]; };
struct C_0086BA78 { u32 unk0[3]; virtual ~C_0086BA78() {} virtual void unk_v1(); };
extern "C" void func_0098BEF0(O*);
extern "C" C_0086BA78 func_00984190(const C_0086BA78& a, const C_0086BA78& b);
extern "C" C_0086BA78 func_001F93C0(const C_0086BA78& a);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_00997C20(O* s) {
    func_0098BEF0(s);
    func_00984190(*(C_0086BA78*)s->unkB10, *(C_0086BA78*)s->unkB00);
    func_00984190(*(C_0086BA78*)s->unkB10, func_001F93C0(*(C_0086BA78*)s->unkB10));
    func_001F94D0(s->unkB10, s->unkA68);
}
