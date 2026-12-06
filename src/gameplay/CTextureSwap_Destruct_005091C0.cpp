#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_00509700(void* p);
struct It5091C0 { void* n; It5091C0(void* p) : n(p) {} It5091C0(const It5091C0& o) : n(o.n) {} };
struct T0_5091C0;
extern "C" It5091C0 func_0050A020(T0_5091C0* t, It5091C0 a, It5091C0 b);
struct T0_5091C0 {
    void* f0; char hdr[4]; void* left;
    It5091C0 begin() { return It5091C0(left); }
    It5091C0 end() { return It5091C0(hdr); }
    void clear() { func_0050A020(this, begin(), end()); }
    ~T0_5091C0() { clear(); }
};
struct T1_5091C0 : T0_5091C0 { ~T1_5091C0() {} };
struct T2_5091C0 : T1_5091C0 { ~T2_5091C0() {} };
class VB_5091C0 { public: virtual void v0(); };
class CTextureSwap : public VB_5091C0 {
public:
    char pad[0x10]; T2_5091C0 t;
    virtual ~CTextureSwap();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CTextureSwap::~CTextureSwap() {
    t.clear();
    func_00509700(this);
}
