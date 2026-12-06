#include "common.h"
struct Row { f32 x, y, z; s32 w; };
struct M { Row r0, r1, r2, r3; };
struct Inner { u8 b0, b1, b2; };
struct Node { char pad[0xC]; void* val; char pad10[4]; Inner* in; };
extern "C" void func_000FEA60(void* it);
struct It {
    Node* p;
    It() {}
    It(Node* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { func_000FEA60(this); return *this; }
};
struct O { char pad[4]; void* o4; char pad8[4]; };
struct E3 { s32 id; s32 z; O* o; E3(s32 i, O* q) : id(i), z(0), o(q) {} };
struct R2 { void* a; s32 b; };
struct S { u32 n0; char hdr[8]; Node* first; s32 n10; };
extern "C" void* func_000D6BD0(unsigned);
void* operator new(unsigned n) { return func_000D6BD0(n); }
extern "C" u32 func_000D63F0(s32 h);
extern "C" u32 func_000D6420(s32 h);
extern "C" s32 func_000DD4F0(void* p);
extern "C" void func_002AFBD0(S* s, void* v);
extern "C" void HeapStack_Push(s32 h);
extern "C" void HeapStack_Pop(void);
extern "C" O* func_002B03E0(O* o);
extern "C" M func_001FA6D0(M* m);
extern "C" void func_002B0420(O* o, void* a, void* b, M* m, s32 c, s32 d, void* e, u8 f);
extern "C" void func_002B0900(O* o, void* a, void* b);
extern "C" void func_00243730(void* p, s32 f);
extern "C" void func_002437A0(void* p, M* m);
extern "C" R2 func_002B01D0(S* s, const E3& e);
extern "C" u32 D_008714B4;
extern "C" s32 func_002AF480(S* s, void* a1, void* a2, s32 a3, void* t0, void* t1, M* mtx, void* t3, u8 st) {
    It it;
    M lm;
    s32 fail = 0;
    if (func_000D63F0(5) < 0x2800) fail = 1;
    if (func_000D6420(5) < 0x19000) fail = 1;
    if (!fail) goto c1;
    return -1;
c1:
    if (func_000DD4F0(a1) != 0) goto c2;
    goto bad;
c2:
    if (s->n0 >= D_008714B4) {
        It end((Node*)s->hdr);
        it = It(s->first);
        goto test;
    body:
        if (it.p->in->b2 == 1) {
            func_002AFBD0(s, it.p->val);
            goto done;
        }
        goto inc;
    inc:
        ++it;
    test:
        if (it != end) goto body;
    }
done:
    if (s->n0 < D_008714B4) goto c3;
    return -1;
c3:
    HeapStack_Push(5);
    O* o = new O;
    if (o) o = func_002B03E0(o);
    M* mp;
    if (mtx) goto hasm;
    mp = 0;
    goto c4;
hasm:
    mp = &lm;
c4:
    if (mtx) lm = func_001FA6D0(mtx);
    func_002B0420(o, a1, a2, mp, 0, 0, t3, st);
    func_002B0900(o, t0, t1);
    if (a3) func_00243730(o->o4, 0);
    else goto a3z;
    goto c5;
a3z:
    func_00243730(o->o4, 1);
c5:
    if (mp) func_002437A0(o->o4, mp);
    HeapStack_Pop();
    func_002B01D0(s, E3(s->n10, o));
    {
        s32 id = s->n10;
        s->n10 = id + 1;
        if (s->n10 < 0) s->n10 = 0;
        return id;
    }
bad:
    return -1;
}
