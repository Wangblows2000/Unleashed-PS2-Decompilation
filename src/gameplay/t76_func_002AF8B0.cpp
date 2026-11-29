#include "common.h"
struct Node { char pad[0x10]; s32 n10; void* p14; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator!=(const It& o) const { return p != o.p; }
    It operator++(int);
};
extern "C" void func_000FEA60(It* it);
inline It It::operator++(int) { It t(*this); func_000FEA60(this); return t; }
struct Map { s32 n0; char hdr[8]; Node* leftmost; };
extern "C" s32 func_002B0410(void* p);
extern "C" void func_002B08A0(void* p);
extern "C" void func_000D6700(void* p);
extern "C" void func_002B0110(Map* m, It it);
extern "C" void func_002AF8B0(Map* m, f32 dt) {
    It it(m->leftmost);
    It end((Node*)m->hdr);
    while (it != end) {
        it.p->n10 = (s32)((f32)it.p->n10 + dt);
        if (func_002B0410(it.p->p14) == 0) {
            func_002B08A0(it.p->p14);
            if (it.p->p14) {
                func_000D6700(it.p->p14);
                it.p->p14 = 0;
            }
            It old(it);
            func_000FEA60(&it);
            func_002B0110(m, old);
        } else {
            func_000FEA60(&it);
        }
    }
}
