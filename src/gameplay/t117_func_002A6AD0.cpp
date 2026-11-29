#include "common.h"
extern "C" char* D_0077F760[];
extern "C" char D_007C3220[];
extern "C" void func_0067D008(void*, char*);
extern "C" void func_0067B560();
struct BS {
    u64 w[2];
    bool test(u32 pos) const {
        if (pos >= 128) {
            func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007C3220);
            func_0067B560();
        }
        const u64* q = w;
        return (q[pos >> 6] & ((u64)1 << (pos & 63))) != 0;
    }
};
extern "C" s32 func_001E8710(const BS*, const BS*);
inline bool less(const BS& a, const BS& b) {
    if (func_001E8710(&a, &b)) return false;
    for (s32 i = 0; i < 128; i++) {
        bool x = a.test(i);
        if (x != b.test(i)) return x;
    }
    return false;
}
struct NodeBase { NodeBase* left; NodeBase* right; };
struct Node : NodeBase { char pad8[8]; BS key; };
struct Map { s32 m0; NodeBase head; };
struct It { NodeBase* n; };
extern "C" void func_002A6AD0(It* out, Map* m, BS* k) {
    NodeBase* x = m->head.left;
    NodeBase* y = &m->head;
    if (x) {
        while (x) {
            const BS* kp = &((Node*)x)->key;
            if (!less(*kp, *k)) {
                y = x;
                x = x->left;
            } else {
                x = x->right;
            }
        }
    }
    const BS* kp;
    if (y == &m->head || (kp = &((Node*)y)->key, less(*k, *kp))) out->n = &m->head;
    else out->n = y;
}
