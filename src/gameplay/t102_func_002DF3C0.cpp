#include "common.h"
// Creates a shared_ptr to a new C_00853568 built from a shared_ptr copy and a float (TENTATIVE roles).
// The outer Tag local only reproduces the stack slot of the iterator tag (0x6C); TENTATIVE source shape.
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
struct C_0084A630 {
    int a; char pad[8];
    C_0084A630() : a(0) {}
    virtual ~C_0084A630();
};
struct C_0084A640 : C_0084A630 {
    C_0084A640() {}
    virtual ~C_0084A640();
};
struct Cnt {
    C_0084A720* pi_;
    Cnt(const Cnt& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
};
struct SP { void* px; Cnt pn; };
struct Tag { Tag() {} };
struct Str;
extern "C" int func_00681AF0(const char* s);
extern "C" void func_000DD1C0(Str* s, u32 n);
extern "C" Str* func_000DCE20(Str* s, u32 pos, u32 n, const char* first, const char* last, Tag t);
struct Str {
    u32 w[3];
    Str(const char* s, Tag t) {
        u32* p = (u32*)this;
        for (u32 i = 0; i < 3; i++) p[i] = 0;
        u32 n = func_00681AF0(s);
        func_000DD1C0(this, n);
        func_000DCE20(this, 0, 0, s, s + n, t);
    }
};
struct C_00853568 : C_0084A640 {
    SP sp;
    Str s;
    f32 f;
    C_00853568(const SP& p, f32 v, Tag t) : sp(p), s(0, t), f(v) {}
    virtual ~C_00853568();
};
struct C_00853550 : C_0084A720 {
    C_00853568* px_;
    C_00853550(C_00853568* p) : px_(p) {}
    virtual ~C_00853550();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00853568* px; C_0084A720* pi; };
inline void T102Throw() { C_0084A6B0 e; func_000D15C0(e); }
extern "C" void func_002DF3C0(R* t, const SP* a, const f32* b) {
    Tag tag;
    HeapStack_Push(2);
    C_00853568* o = new C_00853568(*a, *b, tag);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_00853550(o);
    if (t->pi == 0) {
        delete o;
        T102Throw();
    }
    func_000E9D30(&t->pi, o, o);
}
