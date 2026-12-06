#include "common.h"
struct Node { char pad[0x18]; char x18[0x14]; char x2C[0x14]; s32 x40; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct Map { char pad[4]; char hdr[8]; Node* first; };
extern "C" void func_000FEA60(It*);
extern "C" s32 func_002C0000(void*);
extern "C" void BoostFunction_InvokeChecked_F32Arg(void*, f32);
extern "C" void func_002BFE90(Map*, It);
extern "C" void func_002BFDC0(Map* m, f32* t) {
    It it(m->first);
    It end((Node*)m->hdr);
    while (it != end) {
        It nx(it);
        func_000FEA60(&nx);
        if (func_002C0000(it.p->x2C)) {
            BoostFunction_InvokeChecked_F32Arg(it.p->x18, *t);
            if (it.p->x40) {
                if (--it.p->x40 == 0) func_002BFE90(m, it);
            }
        }
        it = nx;
    }
}
