#include "common.h"
// Recursive walk over a node tree (first child / next sibling links), processing each 0x144-byte output record.
struct T102Node { char pad[4]; int type; char pad2[0x34 - 8]; u32 flags; };
struct T102Out { char pad[0x18]; int unk18; char pad2[0x144 - 0x1C]; };
struct T102Link { int child; int next; };
struct T102Tree { char pad[4]; T102Node** nodes; char pad2[4]; T102Link* links; };
struct T102Self { char pad[4]; T102Out* outs; };
extern "C" void func_0028E300(T102Out* o, T102Node* n, void* ctx);
extern "C" void func_0028E420(T102Out* o, T102Node* n, void* ctx, void* arg);
extern "C" void func_0028EBD0(T102Out* o);
extern "C" void func_0028EA20(T102Self* self, int idx, T102Tree* tree, T102Out* parent, void* ctx, void* arg) {
    T102Out* o = &self->outs[idx];
    T102Node* n = tree->nodes[idx];
    switch (n->type) {
    case 0:
        func_0028E300(o, n, ctx);
        break;
    case 1:
        func_0028E300(o, n, ctx);
        break;
    case 2:
        func_0028E420(o, n, ctx, arg);
        break;
    }
    u32 f = n->flags;
    if (!(f & 0x400) || !(f & 0x800) || !(f & 2)) func_0028EBD0(o);
    if (tree->links[idx].child >= 0) func_0028EA20(self, tree->links[idx].child, tree, o, ctx, arg);
    if (parent && o->unk18) func_0028EBD0(parent);
    if (tree->links[idx].next >= 0) func_0028EA20(self, tree->links[idx].next, tree, parent, ctx, arg);
}
