#include "common.h"
extern "C" void func_001F9760(void* a, const void* b);
extern "C" char D_007C2DD0[];
extern "C" char D_0086CAC8[];
struct V { u8 b[0xC]; void* vt; };
struct T { V a; V b; s32 unk20; s32 unk24; s32 unk28; };
extern "C" T* CVector_Construct3_MORAY(T* s) {
    s->a.vt = D_0086CAC8;
    func_001F9760(&s->a, D_007C2DD0);
    s->b.vt = D_0086CAC8;
    func_001F9760(&s->b, D_007C2DD0);
    s->unk20 = 0;
    s->unk24 = 0;
    s->unk28 = 0;
    return s;
}
