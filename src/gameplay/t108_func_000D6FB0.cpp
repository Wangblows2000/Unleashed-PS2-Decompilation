// Recursive quadtree clear; the inlined recursion/destructor levels are written out explicitly
// (reconstruction device, not the original source form).
#include "common.h"
struct M { int a; int n; };
struct Node { char p0[0xC]; M m; char p14[4]; Node* kids[4]; };
extern "C" int func_000D71C0(M*);
extern "C" void func_000D71B0(M*);
extern "C" int func_000D71A0(M*);
extern "C" void func_000D7190(M*);
extern "C" void func_000D6D80(Node*, int);
extern "C" void func_000D6CA0(M*, int);
extern "C" void func_000D6D10(M*, int);
extern "C" void func_000D6BF0(Node*);
extern "C" void func_000D6FB0(Node* t);
inline void clear3(Node* g) {
    if (func_000D71A0(&g->m)) func_000D7190(&g->m);
    for (int k = 0; k < 4; k++) {
        if (g->kids[k]) {
            func_000D6FB0(g->kids[k]);
            func_000D6D80(g->kids[k], 1);
            g->kids[k] = 0;
        }
    }
}
extern "C" void func_000D6FB0(Node* t) {
    if (t->m.n) t->m.n = 0;
    for (int i = 0; i < 4; i++) {
        Node* c = t->kids[i];
        if (c) {
            if (func_000D71C0(&c->m)) func_000D71B0(&c->m);
            for (int j = 0; j < 4; j++) {
                Node* g = c->kids[j];
                if (g) {
                    clear3(g);
                    Node* g2 = c->kids[j];
                    if (g2) {
                        func_000D6FB0(g2);
                        func_000D6CA0(&g2->m, -1);
                        func_000D6BF0(g2);
                    }
                    c->kids[j] = 0;
                }
            }
            Node* c2 = t->kids[i];
            if (c2) {
                clear3(c2);
                if (&c2->m) func_000D6D10(&c2->m, 0);
                func_000D6BF0(c2);
            }
            t->kids[i] = 0;
        }
    }
}
