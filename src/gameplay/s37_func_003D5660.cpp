#include "common.h"
extern "C" void func_001F94C0(void* a);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" CVector func_001F9D00(int a);
extern "C" void func_003D4EA0(CVector* v, int a, int b, const CVector& c);
extern "C" void func_003D5500(CVector* v, int a, int b);
extern "C" void func_003D5660(int a, int b, int c, int d) {
    CVector v;
    func_003D4EA0(&v, a, b, func_001F9D00(d));
    func_003D5500(&v, c, d);
}
