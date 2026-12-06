#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D6BF0(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void* func_0016E830(void*);
extern "C" char* func_001761D0(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_00183660(void*);
extern "C" void func_0016E200(void*, int);
extern "C" void func_0016E210(void*, int);
extern "C" void func_0016E220(void*, int);
extern "C" void func_0016DF60(void*, int);
extern "C" u8 D_008711B0;
extern "C" void* D_00871068;
extern "C" char D_007BDE20[];
void* operator new(unsigned int n) { return func_000D6BD0(n); }
void operator delete(void* p) { func_000D6BF0(p); }
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
extern "C" CVector func_0016DE60(void*);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
class boost_any_placeholder { public: virtual ~boost_any_placeholder() {} };
class boost_any_holder_bool : public boost_any_placeholder { public: u8 f; boost_any_holder_bool(u8 v) : f(v) {} virtual ~boost_any_holder_bool() {} };
extern "C" void func_001E2EC0(void* s) {
    char l70[16];
    char l60[16];
    CVector t = func_000ED300(func_0016DE60(s), CVector(0.0f, 22.0f, 0.0f));
    void* obj = func_0016E830(s);
    func_000DCC90(l70, D_007BDE20);
    boost_any_placeholder** slot = (boost_any_placeholder**)(func_001761D0((char*)obj + 0x28, l70) + 0xC);
    boost_any_placeholder* n = new boost_any_holder_bool(D_008711B0);
    boost_any_placeholder* old = *slot;
    *slot = n;
    delete old;
    func_000D2760(l70, -1);
    func_000DCC90(l60, D_00871068);
    func_0016E760(s, l60);
    func_000D2760(l60, -1);
    func_00183660(s);
    func_0016E200(s, 0);
    func_0016E210(s, 0);
    func_0016E220(s, 0);
    func_0016DF60(s, 0);
}
