// Recursion inlined two levels; accessor bodies func_00239D70/func_000EAF00 are TENTATIVE (only their call
// sites at depth 3 are verified). #pragma inline_depth(2) + keep pointer reproduce the original inlining.
#pragma inline_depth(2)
#include "common.h"
struct Node;
extern "C" Node* func_000FDA10(Node*, int);
extern "C" int func_00681890(const char*, const char*);
struct Node {
    char p0[8]; const char* name; char pC[0x1C - 0xC]; int count;
};
extern "C" inline const char* func_00239D70(Node* n) { return n->name; }
extern "C" inline int func_000EAF00(Node* n) { return n->count; }
extern "C" inline Node* func_00239B80(void* ctx, Node* n, const char* s) {
    if (func_00681890(s, func_00239D70(n)) == 0) return n;
    Node* c;
    int cnt = func_000EAF00(n);
    for (int i = 0; i < cnt; i++) {
        c = func_000FDA10(n, i);
        if (func_00681890(s, func_00239D70(c)) == 0) return c;
        Node* r = func_00239B80(ctx, c, s);
        if (r) return r;
    }
    return 0;
}
void* keep_00239B80 = (void*)func_00239B80;
