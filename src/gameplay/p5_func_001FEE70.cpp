#include "common.h"
struct M { unsigned long w[2]; };
struct A { unsigned long w[2]; } __attribute__((aligned(16)));
template <class T1, class T2> struct P {
    T1 first;
    T2 second;
    P(const T1& a, const T2& b) : first(a), second(b) {}
    template <class U1, class U2> P(const P<U1, U2>& p) : first(p.first), second(p.second) {}
};
template <class T1, class T2> inline P<T1, T2> mkp(T1 a, T2 b) { return P<T1, T2>(a, b); }
typedef P<A, M> Key;
struct Node { char pad[0x10]; Key k; s32 v; };
struct It { Node* n; };
struct IB { It it; s32 b; };
struct Map {
    s32 m0;
    char hdr[4];
};
struct Vec {
    s32 m0;
    s32 size;
    Key* data;
};
extern "C" It func_001FF760(Map*, const Key&);
extern "C" IB func_00200220(Map*, const P<const Key, s32>&);
extern "C" void func_001FF9B0(Vec*, Key*, s32, const Key&);
extern "C" Map* D_00872F8C;
extern "C" Vec* D_00872F90;
extern "C" s32 func_001FEE70(M* pa, M* pb) {
    A ta;
    *(M*)&ta = *pa;
    M tb = *pb;
    Key key(ta, tb);
    Node* n = func_001FF760(D_00872F8C, key).n;
    if (n != (Node*)D_00872F8C->hdr) {
        return n->v;
    }
    Vec* v = D_00872F90;
    Key* pos = v->data + v->size;
    s32 idx = *(volatile s32*)&v->size;
    func_001FF9B0(v, pos, 1, key);
    func_00200220(D_00872F8C, mkp(key, idx));
    return idx;
}
