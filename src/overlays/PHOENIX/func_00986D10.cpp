/*
 * func_00986D10 -- PS2ROOT/BIN/PHOENIX.BIN, runtime 0x00986D10, 156 bytes (boss overlay, gameplay).
 * Releases 7 reference-counted objects held at +0xAB0: for each non-null slot, if the object's 16-bit field at
 * +4 is non-zero, decrements the signed 16-bit count at +6 and deletes the object when it reaches 0 (virtual
 * deleting destructor: vtable +0x8, flag 1 in $a1, with delete's own null test); the slot is then cleared.
 * The s16 result is sign-extended with dsll32/dsra32 16 before the zero test.
 * Register-proven: this $a0; vptr at +0, slot 0 = destructor. Meaning of +4 (enabled/managed flag?) and all
 * names TENTATIVE.
 */
#include "common.h"
struct UnkPhxRef {
    virtual ~UnkPhxRef();
    u16 unk4;
    s16 unk6;
};
struct UnkPhx986D10 {
    u8 unk0[0xAB0];
    UnkPhxRef* unkAB0[7];
};
extern "C" void func_00986D10(UnkPhx986D10* self) {
    u32 i;
    for (i = 0; i < 7; i++) {
        UnkPhxRef* p = self->unkAB0[i];
        if (p != 0) {
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) {
                    delete p;
                }
            }
            self->unkAB0[i] = 0;
        }
    }
}
