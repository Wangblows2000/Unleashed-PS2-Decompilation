/*
 * func_000FFD20 -- SLUS_218.46, 0x000FFD20, 80 bytes. Names are placeholders.
 * Object with a vptr at +0x24. Calls virtual slot 4 when the word at +0x10 is nonzero,
 * otherwise virtual slot 5 when the word at +0x18 is nonzero.
 * TENTATIVE: class layout; meaning of the slots and fields.
 */
#include "common.h"
class H000FFD20 {
public:
    char pad[0x24];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern "C" void func_000FFD20(H000FFD20* self) {
    if (*(s32*)((u8*)self + 0x10) != 0) {
        self->v4();
    } else if (*(s32*)((u8*)self + 0x18) != 0) {
        self->v5();
    }
}
