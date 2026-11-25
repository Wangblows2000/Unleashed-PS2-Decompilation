#include "common.h"
struct C_0086F090 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    ~C_0086F090() {}
};
struct CC_009853F0 : C_0086F090 {
    CC_009853F0(void* a, const C_0086F090& b);
};
struct M { u8 b[0x40]; };
struct T { u8 p0[0xB70]; M unkB70[0x50]; u8 p1[0x5B94 - 0xB70 - 0x40 * 0x50]; s32 unk5B94; };
extern "C" C_0086F090 func_001F9D00(M* m);
extern "C" void func_0098A690(T* s, void* x) {
    C_0086F090 v = func_001F9D00(&s->unkB70[s->unk5B94]);
    CC_009853F0 t(x, v);
}
