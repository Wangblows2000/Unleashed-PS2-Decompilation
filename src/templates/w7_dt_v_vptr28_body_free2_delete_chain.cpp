// Family template (single layout): MW C++ virtual destructor of C_@A0@ (vtable @A0@, no base, vptr at +0x28 after
// the data) with a user body: delete[] the buffers at +0x10 and +0x18 (each after a null check; __dla__FPv),
// clear them and the word at +0xC, then delete every object of the singly linked chain starting at +0x14
// (next pointer at +0x13C; virtual destructor slot 0). Deleting path calls operator delete (__dl__FPv).
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct W7ChainNode {
    virtual ~W7ChainNode();
    u8 pad[0x138];
    W7ChainNode* next;
};
struct C_@A0@ {
    u8 pad0[0xC];
    s32 n;
    u8* buf0;
    W7ChainNode* head;
    u8* buf1;
    u8 pad1[0xC];
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (buf0) delete[] buf0;
    if (buf1) delete[] buf1;
    buf0 = 0;
    buf1 = 0;
    n = 0;
    W7ChainNode* p = head;
    while (p) {
        W7ChainNode* nx = p->next;
        delete p;
        p = nx;
    }
}
