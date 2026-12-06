#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_001F9760(void*, const void*);
extern "C" u8 D_0084A2C0[];
class CVector;
class CVectorSq { public: virtual void v0(); char* p;
    CVectorSq(const CVector& v);
};
CVectorSq::CVectorSq(const CVector& v) {
    char* q;
    if ((q = (char*)func_000D6BD0(0x10)) != 0) {
        *(void**)(q + 0xC) = D_0084A2C0;
        func_001F9760(q, &v);
    }
    p = q;
}
