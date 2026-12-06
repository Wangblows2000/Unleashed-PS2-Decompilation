#include "common.h"
struct Node { Node* l; Node* r; u32 parent; s32 key; void* val; };
struct It;
extern "C" void func_008F38F0(It* it);
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    It operator++(int) { It t(*this); func_008F38F0(this); return t; }
};
struct Tree { s32 size; Node* root; s32 u8_; Node* left; };
extern "C" void func_008F3BD0(Tree* t, const It& it);
extern "C" void CVector_Destruct56(void* p, s32 f);
extern "C" void func_008F1740(u8* self) {
    It it(((Tree*)(self + 0xBC0))->left);
    while (((Tree*)(self + 0xBC0))->size != 0) {
        if (it.p->val) {
            CVector_Destruct56(it.p->val, 1);
            it.p->val = 0;
        }
        func_008F3BD0((Tree*)(self + 0xBC0), it++);
    }
}
