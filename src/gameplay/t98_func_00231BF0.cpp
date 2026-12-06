#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop();
extern "C" void func_001FA490(void*, const void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A720 {
public:
    s64 use_count_;
    s64 weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720();
    virtual void dispose();
    void add_ref_copy() { ++use_count_; }
};
struct SP0 { void* px; C_0084A720* pn; };
struct SPC {
    void* px; C_0084A720* pn;
    SPC(const SPC& o) : px(o.px), pn(o.pn) { if (pn) pn->add_ref_copy(); }
};
struct M { f32 m[16]; M(const M& o) { func_001FA490(this, &o); } };
class C_0084A630 { public: s32 x0; char pad4[8]; C_0084A630() : x0(0) {} virtual ~C_0084A630(); };
class C_0084A640 : public C_0084A630 { public: C_0084A640() {} virtual ~C_0084A640(); };
class C_00850A68 : public C_0084A640 {
public:
    SPC sp; s32 x18; s32 x1C; M m; s32 x60; char pad64[0xC];
    C_00850A68(const SPC& a, s32 b, s32 c, const M& mm, s32 d) : sp(a), x18(b), x1C(c), m(mm), x60(d) {}
    virtual ~C_00850A68();
};
typedef C_00850A68 T;
class C_00850A50 : public C_0084A720 { public: T* px; C_00850A50(T* p) : px(p) {} virtual ~C_00850A50(); };
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(C_0084A720**, T*, T*);
struct SP {
    T* px; C_0084A720* pn;
    SP(T* p) : px(p), pn(0) {
        pn = new C_00850A50(p);
        if (pn == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" SP func_00231BF0(const SPC& a, const s32& b, const s32& c, const M& m, const s32& d) {
    HeapStack_Push(2);
    T* p = new T(a, b, c, m, d);
    HeapStack_Pop();
    return SP(p);
}
