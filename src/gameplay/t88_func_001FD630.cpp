#include "common.h"
class hkpClosestCdPointCollector;
extern "C" void hkpCdPointCollector_Construct2(hkpClosestCdPointCollector* p, s32 f);
class hkpClosestCdPointCollector {
public:
    virtual ~hkpClosestCdPointCollector() { hkpCdPointCollector_Construct2(this, 0); }
    f32 a;
    char pad[0x8];
    char x10[0x1C];
    f32 b;
    s32 c;
    char pad2[0x14];
    hkpClosestCdPointCollector() : a(3.40282e38f), b(3.40282e38f), c(0) { a = 3.40282e38f; }
};
class UnkVirt_001FD630 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(hkpClosestCdPointCollector* l, s32 f);
    char pad[4];
    char* x8;
};
extern "C" UnkVirt_001FD630* func_001FACF0(void* s);
extern "C" void func_005F38B0(void* p);
extern "C" void func_005F38C0(void* p);
extern "C" void func_0054A410(void* p);
extern "C" void func_0054A4D0(void* p);
extern "C" void func_001F13B0(void* o, void* p);
struct G1 {
    char* p;
    G1(char* q) : p(q) { if (q) func_005F38B0(q); }
    ~G1() { if (p) func_005F38C0(p); }
};
struct G2 {
    char* p;
    G2(char* q) : p(q) { if (q) { func_0054A410(q + 0x98); func_0054A410(*(char**)(q + 0x54) + 8); } }
    ~G2() { char* q = p; if (q) { func_0054A4D0(*(char**)(q + 0x54) + 8); func_0054A4D0(q + 0x98); } }
};
extern "C" bool func_001FD630(void* s, void* out) {
    hkpClosestCdPointCollector l;
    {
        G1 g1(func_001FACF0(s)->x8);
        G2 g2(func_001FACF0(s)->x8);
        func_001FACF0(s)->v14(&l, 0);
    }
    s32 b = l.c != 0;
    if (b) {
        func_001F13B0(out, l.x10);
        return true;
    }
    return false;
}
