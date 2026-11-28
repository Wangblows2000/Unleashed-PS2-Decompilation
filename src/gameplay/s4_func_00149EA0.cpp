#include "common.h"
struct N { char pad[0xC]; N* a; N* b; };
extern "C" void func_00149EA0(N** head, N* n) {
    if (n->b) n->b->a = n->a;
    else *head = n->a;
    if (n->a) n->a->b = n->b;
    n->a = 0;
    n->b = 0;
}
