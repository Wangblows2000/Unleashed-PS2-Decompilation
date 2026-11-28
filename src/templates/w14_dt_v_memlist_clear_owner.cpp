// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@, vptr +0, no base) with a member list head
// CD_@A1@ at +4 (node {prev, next}; destructor out of line). User body: for each element of the list (elements are
// nodes with an owner pointer at +8), clear the owner's word at +4. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
struct UnkOwner_@SELF@ {
    u32 unk0;
    void* link;
};
struct UnkNode_@SELF@ {
    UnkNode_@SELF@* prev;
    UnkNode_@SELF@* next;
};
struct UnkLink_@SELF@ : UnkNode_@SELF@ {
    UnkOwner_@SELF@* owner;
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkNode_@SELF@ {
    ~CD_@A1@();
};
#endif
struct C_@A0@ {
    virtual ~C_@A0@();
    CD_@A1@ list;
};
C_@A0@::~C_@A0@() {
    UnkNode_@SELF@* n = list.next;
    UnkNode_@SELF@* end = &list;
    while (n != end) {
        ((UnkLink_@SELF@*)n)->owner->link = 0;
        n = n->next;
    }
}
