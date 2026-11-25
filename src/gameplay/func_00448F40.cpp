/*
 * func_00448F40 -- SLUS_218.46, 0x00448F40, 112 bytes. Names are placeholders; original source file unknown.
 * Releases an intrusively ref-counted object held at self+0x20: if its u16 at +4 is non-zero, decrements the
 * s16 count at +6 and deletes the object through its virtual destructor (vtable slot 0, deleting flag 1) when
 * it reaches zero; the pointer is cleared in both cases.
 * Register-proven: self=$a0. TENTATIVE: meaning of +4/+6 fields.
 */
#include "common.h"
struct Unk448F40Ref {
    virtual ~Unk448F40Ref();
    u16 unk4;
    s16 unk6;
};
struct Unk448F40 {
    u8 unk0[0x20];
    Unk448F40Ref* unk20;
};
extern "C" void func_00448F40(Unk448F40* self) {
    Unk448F40Ref* ref = self->unk20;
    if (ref != 0) {
        if (ref->unk4 != 0) {
            if (--ref->unk6 == 0) {
                delete ref;
            }
        }
        self->unk20 = 0;
    }
}
