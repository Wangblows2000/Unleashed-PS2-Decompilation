#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" int D_00872CDC;
class TObject {
public:
    int m0;
    u16 flags; char p6[2];
    TObject* prev;
    TObject* next;
    TObject* parent;
    TObject* child;
    char p18[4];
    virtual ~TObject();
    void operator delete(void* p) { func_000D6BF0(p); }
};
TObject::~TObject() {
    if (flags & 0x20) {
        for (;;) {
            asm volatile("nop\n nop\n nop\n nop\n nop");
        }
    }
    flags |= 0x20;
    while (child) delete child;
    if (parent) {
        if (prev == this) {
            parent->child = 0;
        } else if (parent->child == this) {
            parent->child = next;
            prev->next = 0;
            if (next) next->prev = prev;
        } else {
            prev->next = next;
            if (next) next->prev = prev;
            else parent->child->prev = prev;
        }
    }
    D_00872CDC--;
}
