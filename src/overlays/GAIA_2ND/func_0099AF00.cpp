#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086F090 {
    u32 unk0[3];
    C_0086F090(const char* s) { func_001F9760(this, s); }
    virtual ~C_0086F090() {}
    virtual void unk_v1();
};
struct O_B { u8 unk0[0x1c]; };
struct O : O_B {
    virtual void v0();
    virtual f32 v1();
    u8 unk20[0x500]; u8 unk520[0x80]; char unk5A0[16];
};
extern "C" void func_001F94D0(void*, f32);
extern "C" C_0086F090 func_009967F0(void*, const C_0086F090&);
extern "C" void func_00278B40(O*, const C_0086F090&);
extern "C" void func_0099AF00(O* s) {
    f32 f = s->v1();
    C_0086F090 t(s->unk5A0);
    func_001F94D0(&t, f);
    func_00278B40(s, func_009967F0(s->unk520, t));
}
