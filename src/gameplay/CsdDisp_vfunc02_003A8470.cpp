#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D0230(void*);
extern "C" void func_000D02D0(void*, s32);
struct M { u8 p[0x28]; s32 f28; bool is4() { return f28 == 4; } };
extern M* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_00890FB0[];
class CC_003457F0 {
public:
    u8 pad0[0x94];
    u8 b94;
    u8 pad95[0xA4 - 0x95];
    s32 fA4;
    u8 padA8[0xD0 - 0xA8];
    CC_003457F0(void* o);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct W { u8 p[0x588]; CC_003457F0* f588; u8 p2[0x6C8 - 0x58C]; CC_003457F0* f6C8; u8 p3[0x73C - 0x6CC]; CC_003457F0* f73C; };
struct S { u8 p[0x50]; W* f50; };
static inline M* inst() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            __register_global_object(D_00874500, (void*)func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = (M*)D_00874500;
    }
    return D_00872C08;
}
extern "C" void CsdDisp_vfunc02(S* s) {
    s32 c = inst()->f28 == 4;
    if (!c) {
        s->f50->f588 = new CC_003457F0(s);
    }
    s->f50->f6C8 = new CC_003457F0(s);
    s->f50->f73C = new CC_003457F0(s);
    CC_003457F0* a = s->f50->f6C8;
    a->b94 = 0;
    a->fA4 = 0;
    CC_003457F0* b = s->f50->f73C;
    b->b94 = 0;
    b->fA4 = 0;
}
/* CsdDisp_vfunc02 was func_003A8470 (address 0x003A8470); evidence: analysis/naming/names.csv */
