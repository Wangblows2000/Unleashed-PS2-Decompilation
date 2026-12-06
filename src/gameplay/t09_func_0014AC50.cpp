#include "common.h"
struct Node { char pad[0x10]; Node* next; char pad2[4]; u32 hash; };
struct HT { Node** b; s32 n; };
extern "C" Node** func_0013EAD0(s32 sz);
extern "C" void func_0067ECC8(void* p, s32 c, s32 n);
extern "C" void __dla__FPv_thunk(void* p, s32 sz);
extern "C" void func_0014AC50(HT* h, s32 n) {
    s32 oldN = h->n;
    Node** old = h->b;
    h->n = n;
    h->b = func_0013EAD0(n << 2);
    func_0067ECC8(h->b, 0, h->n << 2);
    for (s32 i = 0; i < oldN; i++) {
        Node* p = old[i];
        while (p) {
            Node* next = p->next;
            u32 idx = p->hash & (h->n - 1);
            p->next = h->b[idx];
            h->b[idx] = p;
            p = next;
        }
    }
    __dla__FPv_thunk(old, oldN << 2);
}
