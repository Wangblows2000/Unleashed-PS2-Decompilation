#include "common.h"
struct T { u8 p0[0x4D0]; u8 unk4D0[0x594 - 0x4D0]; void* unk594; };
extern "C" s32 func_0039CCB0(void* m, s32 id, void* out, void* base);
extern "C" void func_001FA490(void* out, void* in);
extern "C" s32 func_00984A90(T* s, s32 id, void* out) {
    if (s->unk594) {
        if (func_0039CCB0(s->unk594, id, out, s->unk4D0)) return 1;
    }
    func_001FA490(out, s->unk4D0);
    return 0;
}
