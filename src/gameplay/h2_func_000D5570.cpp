#include "common.h"
struct H2Obj5570 {
    u8 unk0[0xC];
    s32 unkC;
    s32 unk10;
};
extern "C" u8 func_000D5570(H2Obj5570* self) {
    s32 v = self->unkC;
    s32 r = 0 < v;
    if (r != 0) {
        r = (u8)(0 < (v - self->unk10));
    }
    return (u8)r;
}
