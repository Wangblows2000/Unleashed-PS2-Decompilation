#include "common.h"
struct N_001660F0 { N_001660F0* left; N_001660F0* right; u32 parent; };
static inline N_001660F0* par_001660F0(N_001660F0* n) { return (N_001660F0*)(n->parent & ~1u); }
extern "C" void func_001660F0(N_001660F0** it) {
    if ((*it)->left) {
        N_001660F0* n = (*it)->left;
        while (n->right) n = n->right;
        *it = n;
    } else {
        for (;;) {
            N_001660F0* n = *it;
            N_001660F0* p = par_001660F0(n);
            if (n != p->left) { *it = p; break; }
            *it = p;
        }
    }
}
