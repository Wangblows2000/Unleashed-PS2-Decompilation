#include "common.h"
struct CVector_KEEPER {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual void v0();
    ~CVector_KEEPER() {}
};
struct CC_00984890 : CVector_KEEPER {
    CC_00984890(void* a, const char* b);
};
extern "C" char D_007C2DD0[];
struct T { u8 p0[0xD50]; u8 unkD50[0x1048 - 0xD50]; s32 unk1048; u8 p1[0x110C - 0x104C]; s32 unk110C; };
extern "C" void func_00993790(T* s, s32 a);
extern "C" void func_00987DA0(T* s, s32 a, s32 b) {
    s->unk1048 = a;
    s->unk110C = b;
    if (s->unk1048 != 3) {
        CC_00984890 t(s->unkD50, D_007C2DD0);
    }
    func_00993790(s, 3);
}
