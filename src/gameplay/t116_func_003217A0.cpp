#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    Cnt* pi;
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct CO_000DCC90_000D2760 {
    u32 f; u32 n; char* p;
    CO_000DCC90_000D2760(const char*);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
class boost_any_placeholder { public: boost_any_placeholder() {} virtual ~boost_any_placeholder(); };
class boost_any_holder_bool : public boost_any_placeholder {
public:
    u8 b4;
    boost_any_holder_bool(u8 b) : b4(b) {}
    virtual ~boost_any_holder_bool();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" char* func_00164070(char*);
extern "C" void func_002094B0(char*);
extern "C" void func_001832D0(char*, const char*);
extern "C" int func_0018A790(char*, char*);
extern "C" int func_00182E50(char*);
extern "C" SP func_00163F10(char*, const Str&, f32);
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00164080(char*);
extern "C" int func_001856C0(char*, int);
struct AP { boost_any_placeholder* p; AP& operator=(boost_any_placeholder* n) { boost_any_placeholder* old = p; p = n; delete old;  return *this; } };
struct MapNode { char pad[0xC]; AP v; };
extern "C" MapNode* func_001761D0(char*, const Str&);
static inline void put(boost_any_placeholder* n, AP& a) { a = n; }
extern "C" char D_007C2DD0[];
extern "C" char D_007D4380[];
extern "C" const char* D_0087199C;
extern "C" const char* D_008719A0;
extern "C" u8 D_008719AC;
extern "C" f32 D_00873328;
extern "C" void func_003217A0(char* self) {
    char* s1 = func_00164070(self);
    func_002094B0(self);
    func_001832D0(s1, D_007C2DD0);
    if (func_0018A790(s1, self)) return;
    if (func_00182E50(s1)) {
        func_00163F10(self, Str(D_0087199C), 0.0f);
        return;
    }
    int h;
    f32 r;
    f32 lim;
    if (func_00167510(*(int*)(s1 + 0x114), &h, &r, 0x34)) {
        lim = r * func_00167660(h);
    } else {
        lim = D_00873328;
    }
    if (func_00164080(self) <= lim) {
        if (!func_001856C0(s1, 0x3F)) return;
    }
    put(new boost_any_holder_bool(D_008719AC), func_001761D0(self + 0x28, Str(D_007D4380))->v);
    func_00163F10(self, Str(D_008719A0), 0.0f);
}
