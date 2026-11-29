/* t10: ENM_NIGH 0x008F4A80, 112 bytes. Doubly linked list erase (member of a list whose first word is the element count): unlink the iterator's node, advance the iterator, free the node, decrement the count and return the iterator; roles TENTATIVE. */
#include "common.h"
struct N { N* prev; N* next; };
extern "C" void func_000D6BF0(void* p);
struct It {
    N* p;
    It(const It& o) : p(o.p) {}
};
struct UnkList_008F4A80 {
    s32 count;
    It erase(It it);
};
It UnkList_008F4A80::erase(It it) {
    N* n = it.p;
    it.p = n->next;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    func_000D6BF0(n);
    count--;
    return it;
}
