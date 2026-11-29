#include "common.h"
struct Node { Node* prev; Node* next; s32 pad8; s32 key; };
struct It { Node* p; };
struct List { s32 count; Node* tail; Node* head; };
struct X { char pad[0x10]; List list; };
struct Empty {};
struct Pred { Empty e; X* const& v; Pred(const Empty& e_, X* const& p) : e(e_), v(p) {} };
static inline Pred bind(const Empty& op, X* const& v) { return Pred(op, v); }
struct M { char pad[0x10]; char m10[1]; };
extern "C" void func_000FEA60(It* it);
extern "C" char* func_0010A4E0(void* map, s32* key);
extern "C" void func_0010A300(void* l, Pred p);
extern "C" s32 func_0010BB70(X* x);
extern "C" void func_0010A3F0(M* m, s32* v);
extern "C" void func_0010A720(List* l);
extern "C" void func_0010BBD0(X* x, s32 f);
extern "C" void func_00109FD0(M* m, X* x) {
    It e; e.p = (Node*)&x->list.tail;
    It it; it.p = x->list.head;
    s32 v;
    if (it.p != e.p) {
        Empty eq;
        Pred p = bind(eq, x);
        for (; it.p != e.p; func_000FEA60(&it)) {
            func_0010A300(func_0010A4E0(m->m10, &it.p->key) + 4, p);
        }
    }
    v = func_0010BB70(x);
    func_0010A3F0(m, &v);
    func_0010A720(&x->list);
    func_0010BBD0(x, 0);
}
