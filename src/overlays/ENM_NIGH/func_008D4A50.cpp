/*
 * func_008D4A50 -- PS2ROOT/BIN/ENM_NIGH.BIN, runtime 0x008D4A50, 72 bytes (enemy overlay, gameplay).
 * Finds the element (0x80 bytes) in the array at +0xA80 (count +0xA84, read once) whose int at +4 equals id
 * and returns its address, or null. The original materialises the comparison as a bool (xor + sltiu + beql);
 * a plain `==` in the if, a bool local, or `== true` give other code; an inline bool predicate tested with
 * `!= false` matches (checked). The predicate's existence and name are TENTATIVE.
 * Register-proven: this $a0, id $a1, pointer return $v0. Names/types TENTATIVE.
 */
#include "common.h"
struct UnkEnm8D4A50Elem {
    u8 unk0[4];
    s32 unk4;
    u8 unk8[0x80 - 8];
    bool IsId(s32 id) {
        return unk4 == id;
    }
};
struct UnkEnm8D4A50 {
    u8 unk0[0xA80];
    UnkEnm8D4A50Elem* unkA80;
    s32 unkA84;
};
extern "C" UnkEnm8D4A50Elem* func_008D4A50(UnkEnm8D4A50* self, s32 id) {
    s32 i;
    for (i = 0; i < self->unkA84; i++) {
        UnkEnm8D4A50Elem* e = &self->unkA80[i];
        if (e->IsId(id) != false) {
            return e;
        }
    }
    return 0;
}
