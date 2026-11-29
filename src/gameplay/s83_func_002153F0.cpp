#include "common.h"
extern "C" char* func_001EFA50(void*);
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
extern "C" void func_005F4410(void*);
extern "C" void func_001F1180(void*, void*);
extern "C" void func_005CF460(void*);
struct G1 { char* p; G1(char* q) : p(q) { if (q) func_005F38B0(q); } ~G1() { if (p) func_005F38C0(p); } };
struct G2 { char* p; G2(char* q) : p(q) { if (q) { func_0054A410(q + 0x98); func_0054A410(*(char**)(q + 0x54) + 8); } }
    ~G2() { char* q = p; if (q) { func_0054A4D0(*(char**)(q + 0x54) + 8); func_0054A4D0(q + 0x98); } } };
struct G3 { char* p; G3(char* q) : p(q) { if (q) func_005F4410(q); } ~G3() { if (p) func_0054A4D0(p + 0x68); } };
class W { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
 virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(void*); virtual void v17(void*); virtual void v18(void*); virtual void v19(void*, void*); };
extern "C" void func_002153F0(void* a, void* b) {
    G1 g1(*(char**)(func_001EFA50(a) + 8));
    G2 g2(*(char**)(func_001EFA50(a) + 8));
    G3 g3(func_001EFA50(a));
    if (*(u8*)(func_001EFA50(a) + 0xD8) != 7) {
        char tmp[16];
        func_001F1180(tmp, b);
        char* o = func_001EFA50(a);
        func_005CF460(o);
        ((W*)(o + 0xD0))->v16(tmp);
    }
}
