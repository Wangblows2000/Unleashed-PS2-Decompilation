#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* p);
extern "C" void func_001F9760(C_0084A2C0* p, const C_0084A2C0* o);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Node { Node* prev; Node* next; void* val; };
struct It {
    Node* p;
    It() {}
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    friend bool operator==(const It& a, const It& b) { return a.p == b.p; }
    friend bool operator!=(const It& a, const It& b) { return a.p != b.p; }
};
class CC_00109CA0;
extern "C" void func_00109B10(It* ret, CC_00109CA0* l, It a, It b);
class CC_00109CA0 {
public:
    u32 m0;
    Node* prev;
    Node* first;
    CC_00109CA0();
    It begin() { return It(first); }
    It end() { return It((Node*)&prev); }
    ~CC_00109CA0() { It r; func_00109B10(&r, this, begin(), end()); }
};
struct S2B { char pad[0x114]; void* m114; char pad2[0x68]; f32 f180; void* m184; };
extern "C" {
void func_00202200(void* p, const V* v);
void func_002021F0(void* p, const V* v);
void func_002021B0(void* p, CC_00109CA0* l);
V func_00214E20(void* e);
V func_000DB420(V* d, const V& s);
V func_000ED2F0(const V& a, const V& b);
f32 func_001F93A0(V* v);
void func_002BF4F0(S2B* s, const V* a, const V* b, void* e, f32 f);
}
extern "C" f32 CPyramidColumn_vfunc01(S2B* s, const V* pa, const V* pb) {
    func_00202200(s->m114, pb);
    func_002021F0(s->m114, pa);
    CC_00109CA0 l;
    V a(*pa);
    f32 best = 900000.0f;
    void* e;
    void* found = 0;
    s32 ok = 0;
    V b;
    V c;
    V d;
    func_002021B0(s->m114, &l);
    It last = l.end();
    for (It it = l.begin(); it != last; it.p = it.p->next) {
        e = it.p->val;
        func_000DB420(&b, func_00214E20(e));
        func_000DB420(&d, func_000ED2F0(b, *pa));
        d.y = 0.0f;
        f32 len = func_001F93A0(&d);
        if (len < best) {
            best = len;
            found = e;
            ok = 1;
        }
    }
    s->m184 = found;
    if (!ok) return 0.0f;
    func_002BF4F0(s, pa, pb, found, best);
    return s->f180;
}
/* CPyramidColumn_vfunc01 was func_002BEA70 (address 0x002BEA70); evidence: analysis/naming/names.csv */
