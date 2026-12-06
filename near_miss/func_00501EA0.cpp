// near miss: 0/27 (body shape equal), p kept in t1 across call needs callee knowledge
#include "common.h"
struct Blk { Blk* a; Blk* b; s32 c; s32 d; u32 size; };
extern Blk* D_00873BD8;
extern Blk* D_00873BDC;
extern "C" void func_00501CA0(void*, void*, void*);
extern "C" void func_00501EA0(void* p) {
    func_00501CA0(p, &D_00873BD8, &D_00873BDC);
    Blk* h = D_00873BD8;
    if (h != D_00873BDC && p == (char*)h + 0x20) {
        h->a->b = 0;
        D_00873BD8 = D_00873BD8->a;
        D_00873BDC->a = h;
        h->b = D_00873BDC;
        h->a = 0;
        D_00873BDC = h;
    }
}
