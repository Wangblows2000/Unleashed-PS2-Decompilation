// Family template: as w9_state_enter_switch_motion with another case table, owner fields +0xA90/+0xC04 and a
// four-integer motion call: owner = func_@A0@(state); func_@A1@(owner + 0xA90,
// D_@A2@) returns a 16-byte object (vptr C_@A3@ at +0xC, trivially destroyed); then a switch on owner->unkC04 (0..10)
// selects (id, flag, blend) for func_@A4@(owner, id, flag, 0, blend). Names UNKNOWN.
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
void func_@A4@(void* owner, s32 id, s32 a, s32 b, f32 t);
}
extern "C" void func_@SELF@(void* state) {
    u8* owner = func_@A0@(state);
    s32 id;
    s32 flag;
    f32 t;
    func_@A1@(owner + 0xA90, D_@A2@);
    id = -1;
    flag = 0;
    t = 0.2f;
    switch (*(u32*)(owner + 0xC04)) {
    case 0:
        id = 0x11;
        break;
    case 1:
        id = 0xB;
        break;
    case 2:
        id = 0xB;
        break;
    case 3:
        id = 0xC;
        flag = 1;
        break;
    case 4:
        t = 1.0f;
        id = 0x14;
        break;
    case 5:
        id = 0x13;
        break;
    case 6:
        id = 0x12;
        break;
    case 7:
        id = 0x10;
        break;
    case 8:
        id = 0xD;
        break;
    case 9:
        id = 0xE;
        flag = 1;
        break;
    case 10:
        id = 0xF;
        break;
    }
    func_@A4@(owner, id, flag, 0, t);
}
