// Family template: constructor of C_@A0@ (vptr at +4): +8 = &D_@A1@ (global outside small data), bytes +0 and +1 =
// 0; returns this. Names unknown.
// SYMBOL: __ct__10C_@A0@Fv
#include "common.h"
extern u8 D_@A1@[];
struct C_@A0@ {
    u8 unk0;
    u8 unk1;
    virtual void unk_v0();
    void* unk8;
    C_@A0@();
};
C_@A0@::C_@A0@() {
    unk8 = D_@A1@;
    unk0 = 0;
    unk1 = 0;
}
