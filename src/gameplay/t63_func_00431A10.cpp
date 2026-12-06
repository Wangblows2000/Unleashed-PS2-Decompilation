#include "common.h"
extern "C" void func_001F9760(void* a, const void* b);
class CVector {
public:
    char pad[0xC];
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
extern "C" CVector func_001F9D00(const void*);
extern "C" CVector func_001F9CF0(const void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_00431A10(char* o) {
    CVector e = func_000ED300(func_001F9D00(o + 0xC0), func_0016F6D0(func_001F93C0(func_001F9CF0(o + 0xC0)), 3.4f));
    return e;
}
