// Family template: enemy state enter handler (TENTATIVE): owner = func_@A0@(state); func_@A1@(owner + 0xCD0,
// D_@A2@) returns a 16-byte object (vptr C_@A3@ at +0xC, trivially destroyed); func_@A4@(owner, @N0@, 1, 0, 0, 0.2f);
// func_@A5@(owner, 4); func_@A6@(owner, 1); owner->unkD74 = 1; with probability 1/2 (rand-like func_@A7@)
// func_@A8@(owner, 0x833AE, 0, -1). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    virtual ~C_@A3@() {}
};
extern "C" {
extern const char D_@A2@[];
u8* func_@A0@(void* state);
C_@A3@ func_@A1@(void* dst, const char* s);
void func_@A4@(void* owner, s32 id, s32 a, s32 b, s32 c, f32 t);
void func_@A5@(void* owner, s32 a);
void func_@A6@(void* owner, s32 a);
s32 func_@A7@();
void func_@A8@(void* owner, s32 id, s32 a, s32 b);
}
extern "C" void func_@SELF@(void* state) {
    u8* owner = func_@A0@(state);
    func_@A1@(owner + 0xCD0, D_@A2@);
    func_@A4@(owner, @N0@, 1, 0, 0, 0.2f);
    func_@A5@(owner, 4);
    func_@A6@(owner, 1);
    *(u32*)(owner + 0xD74) = 1;
    if ((s32)(2.0f * (4.656612873077393e-10f * (f32)func_@A7@())) == 0) {
        func_@A8@(owner, 0x833AE, 0, -1);
    }
}
