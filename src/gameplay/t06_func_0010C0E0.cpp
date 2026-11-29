#include "common.h"
struct Node { Node* prev; Node* next; f32 t; s32 v; };
struct It { Node* p; };
struct List { s32 count; Node* tail; Node* head; };
extern "C" It func_0010C8A0(List* l, const It& pos);
static inline It erase(List* l, It pos) { return func_0010C8A0(l, pos); }
class UnkVirt_0010C0E0 {
public:
    char pad[0x1C];
    List list;
    virtual void v0(); virtual void v1(); virtual void v2(s32 v);
};
extern "C" void func_0010C0E0(UnkVirt_0010C0E0* o, f32 dt) {
    if (o->list.count == 0) return;
    It i;
    i.p = o->list.head;
    Node* e = (Node*)&o->list.tail;
    while (i.p != e) {
        Node* n = i.p;
        n->t -= dt;
        if (n->t <= 0.0f) {
            o->v2(n->v);
            i = erase(&o->list, i);
        } else {
            i.p = n->next;
        }
    }
}
