// Family template: enemy state enter handler (TENTATIVE): owner = func_@A0@(state); func_@A1@(owner + 0xCD0,
// D_@A2@) returns a 16-byte object (vptr C_@A3@ at +0xC, trivially destroyed); then a switch on owner->unkAF4 (0..10)
// selects (id, flag, blend) for func_@A4@(owner, id, flag, 0, 0, blend). Names UNKNOWN.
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
}
extern "C" void func_@SELF@(void* state) {
    u8* owner = func_@A0@(state);
    s32 id;
    s32 flag;
    f32 t;
    func_@A1@(owner + 0xCD0, D_@A2@);
    id = -1;
    flag = 0;
    t = 0.2f;
    switch (*(u32*)(owner + 0xAF4)) {
    case 0:
        id = 12;
        break;
    case 1:
        id = 10;
        break;
    case 2:
        id = 10;
        break;
    case 3:
        id = 0x32;
        flag = 1;
        break;
    case 4:
        t = 1.0f;
        id = 15;
        break;
    case 5:
        id = 14;
        break;
    case 6:
        id = 13;
        break;
    case 7:
        id = 11;
        break;
    case 8:
        id = 0x23;
        break;
    case 9:
        id = 0x24;
        flag = 1;
        break;
    case 10:
        id = 0x25;
        break;
    }
    func_@A4@(owner, id, flag, 0, 0, t);
}
