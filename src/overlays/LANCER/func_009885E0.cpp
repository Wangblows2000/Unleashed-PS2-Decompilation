/*
 * func_009885E0 -- PS2ROOT/BIN/LANCER.BIN, runtime 0x009885E0, 164 bytes (boss overlay, gameplay).
 * For every object in the pointer list at +0xB74 (count at +0xB78, read once as the loop bound): mode -1 sets
 * the object's +0x420 to value unconditionally; mode 0 only for objects whose type at +0x50 is 2; mode 1 only
 * for type 3. The element fetch is an inlined bounds-checked getter (null/size test through a bool, then
 * data[i] or 0) that rereads the count. Writing the -1 case as `continue` and loading the type into a local
 * afterwards matches (the load lands in a bnel delay slot); an if/else-if chain reading obj->unk50 in each
 * branch does not (checked).
 * Register-proven: this $a0, mode $a1, value $a2; unsigned index/count (sltu). Names/types TENTATIVE.
 */
#include "common.h"
struct UnkLancer9885E0Obj {
    u8 unk0[0x50];
    s32 unk50;
    u8 unk54[0x420 - 0x54];
    s32 unk420;
};
struct UnkLancer9885E0List {
    UnkLancer9885E0Obj** data;
    u32 count;
    UnkLancer9885E0Obj* Get(u32 i) {
        bool ok = false;
        if (data != 0 && i < count) {
            ok = true;
        }
        if (ok) {
            return data[i];
        }
        return 0;
    }
};
struct UnkLancer9885E0 {
    u8 unk0[0xB74];
    UnkLancer9885E0List unkB74;
};
extern "C" void func_009885E0(UnkLancer9885E0* self, s32 mode, s32 value) {
    u32 n = self->unkB74.count;
    u32 i;
    for (i = 0; i < n; i++) {
        UnkLancer9885E0Obj* obj = self->unkB74.Get(i);
        s32 type;
        if (mode == -1) {
            obj->unk420 = value;
            continue;
        }
        type = obj->unk50;
        if (mode == 0) {
            if (type == 2) {
                obj->unk420 = value;
            }
        } else if (mode == 1) {
            if (type == 3) {
                obj->unk420 = value;
            }
        }
    }
}
