#include "common.h"

struct Val { s32 a; s32 b; };
struct Node { Node* left; Node* right; u32 pc; Val value; };
struct Tree { u32 size; Node* root; };
struct Res { Node* it; u8 ok; Res(Node* n, const u8& b) : it(n), ok(b) {} };

extern "C" u8 D_00871400;
extern "C" u8 D_00871404;
extern "C" Node* RbTree_InsertNode_U64KeyNodePtr(Tree* t, Node* parent, bool comp, bool leftmost, const Val& v);

static inline bool less(const Val& x, const Val& y)
{
    if (x.a == y.a) return x.b < y.b;
    return x.a < y.a;
}

extern "C" Res func_002885A0(Tree* t, const Val& v)
{
    bool comp = true;
    bool leftmost = true;
    Node* j = 0;
    Node* y = (Node*)&t->root;
    Node* x = t->root;
    while (x) {
        y = x;
        if (less(v, x->value)) {
            x = x->left;
            comp = true;
        } else {
            j = x;
            comp = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (!j || less(j->value, v)) {
        return Res(RbTree_InsertNode_U64KeyNodePtr(t, y, comp, leftmost, v), D_00871400);
    }
    return Res(j, D_00871404);
}
