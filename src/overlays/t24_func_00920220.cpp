#include "common.h"
struct E920220 { s32 unk0; s32 unk4; u8 pad8[4]; u16 unkC; u16 padE; };
struct R920220 { E920220* data; u32 count; };
struct O920220 {
    u8 pad0[0xA80];
    void* unkA80;
    u8 padA84[0xC80 - 0xA84];
    s32 unkC80;
    u8 padC84[0xCC8 - 0xC84];
    f32 unkCC8;
    u8 padCCC[0xD34 - 0xCCC];
    s32 unkD34;
    u8 padD38[0x15D4 - 0xD38];
    s32 unk15D4;
    u16 unk15D8;
    u8 pad15DA[0x173C - 0x15DA];
    R920220* unk173C;
    u8 pad1740[0x1798 - 0x1740];
    s32 unk1798;
    s32 unk179C;
};
inline E920220* Lookup920220(O920220* s, u32 j) {
    if (s->unk179C < s->unk1798) {
        R920220* r = (R920220*)((s->unk179C << 3) + (int)s->unk173C);
        if (j < r->count) return &r->data[j];
    }
    return 0;
}
extern "C" f32 func_00238420(void* p);
extern "C" s32 func_00920030(O920220* self, s32 a, s32 b);
extern "C" s32 func_00680488();
extern "C" void func_00926350(O920220* self, s32 st);
extern "C" s32 func_00920220(O920220* self, s32 a) {
    s32 idx = func_00920030(self, a, (s32)(func_00238420(self->unkA80) - self->unkCC8));
    if (idx >= 0) {
    E920220* e = Lookup920220(self, idx);
    switch (e->unk4) {
    case 0:
        if (self->unkC80 != 0) {
            if (e->unkC == 0) {
                func_00926350(self, 7);
            } else {
                self->unk15D4 = 1;
                self->unk15D8 = 0xB4;
                func_00926350(self, 8);
            }
        } else {
            func_00926350(self, 2);
        }
        break;
    case 1:
        func_00926350(self, 5);
        break;
    case 3:
        if (e->unkC < 2) {
            self->unkD34 = e->unkC;
        } else {
            self->unkD34 = func_00680488() % 2;
        }
        func_00926350(self, 4);
        break;
    case 4:
        func_00926350(self, 9);
        break;
    case 5:
        self->unk15D8 = e->unkC;
        func_00926350(self, 8);
        break;
    }
    e->unk0 = 0;
    return 1;
    }
    return 0;
}
