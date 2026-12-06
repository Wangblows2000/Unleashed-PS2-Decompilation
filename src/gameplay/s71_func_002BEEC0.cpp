#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, void* s);
class CVector { public: char pad[0xC]; virtual ~CVector() {}
  CVector() { func_001F94C0(this); }
  CVector(const CVector& o) { func_001F9760(this, (void*)&o); } };
typedef CVector V;
struct R { char b[64]; };
extern "C" char D_00880F30[];
extern "C" R func_001FA2C0(void* a);
extern "C" R func_001FA500(void* a, const R& b);
extern "C" V func_001DA790(const R& a, void* b);
extern "C" V func_000DB420(const V& a, const V& b);
extern "C" V func_002BEEC0(void* unused, void* b, void* c) {
    V loc;
    func_000DB420(loc, func_001DA790(func_001FA500(b, func_001FA2C0(c)), D_00880F30));
    return loc;
}
