#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F9760(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0(void* s) { func_001F9760(this, s); } };
class C_008545C8 : public C_0084A640 {
public:
    C_0084A2C0 m10, m20, m30;
    f32 f;
    u8 b;
    s32 c, d;
    C_008545C8(void* s1, void* s2, void* s3, f32 ff, u8 bb, s32 cc, s32 dd) : m10(s1), m20(s2), m30(s3), f(ff), b(bb), c(cc), d(dd) {}
    virtual ~C_008545C8() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_008545B0 : public C_0084A720 { public: C_008545C8* p; C_008545B0(C_008545C8* q) : p(q) {} virtual ~C_008545B0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_008545C8* px; C_008545B0* pn; };
extern "C" void func_003D78D0(SP* out, void* s1, void* s2, void* s3, f32* pf, u8* pb, s32* pc, s32* pd) {
    HeapStack_Push(2);
    C_008545C8* p = new C_008545C8(s1, s2, s3, *pf, *pb, *pc, *pd);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new C_008545B0(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
