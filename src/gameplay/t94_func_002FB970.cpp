#include "common.h"
struct E8 { u32* r; int x; };
struct It8 {
    E8* p;
    It8(E8* q) : p(q) {}
    bool operator==(const It8& o) const { return p == o.p; }
    bool operator!=(const It8& o) const { return !(*this == o); }
    void operator++() { p++; }
};
struct Tag { Tag() {} };
struct VecE;
extern "C" void func_002FBF20(VecE*, E8*, int, const E8&);
extern "C" void func_002FBDF0(VecE*, E8*, E8*, Tag);
extern "C" void func_002FC440(VecE*, int);
struct VecE {
    int a;
    int n;
    E8* data;
    VecE() : a(0), n(0), data(0) {}
    VecE(const VecE& o) : a(0), n(0), data(0) { func_002FBDF0(this, o.data, o.data + o.n, Tag()); }
    ~VecE() { func_002FC440(this, 0); }
    It8 begin() { return It8(data); }
    It8 end() { return It8(data + n); }
    void push(const E8& e) { func_002FBF20(this, data + n, 1, e); }
};
struct S2F { char pad[0xC]; VecE c2; char pad18[0x24 - 0x18]; VecE c1; };
extern "C" VecE func_002FB970(S2F* s, u32 key) {
    VecE v;
    for (It8 it = s->c1.begin(); it != s->c1.end(); ++it) v.push(*it.p);
    for (It8 it = s->c2.begin(); it != s->c2.end(); ++it) {
        if (key >= it.p->r[0] && key <= it.p->r[1]) v.push(*it.p);
    }
    return v;
}
