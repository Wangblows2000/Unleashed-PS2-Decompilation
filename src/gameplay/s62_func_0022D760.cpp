#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" void func_002383A0(int a, int b, CVector* p, CVector* q);
extern "C" CVector func_001F9310(CVector* a, CVector* b);
extern "C" void func_0022DBD0(void* a, int b, int c, CVector* d);
extern "C" int func_0022D760(char* self, int a, int b) {
    CVector v1;
    CVector v2;
    func_002383A0(*(int*)(self + 4), b, &v1, &v2);
    CVector r = func_001F9310(&v1, &v2);
    func_0022DBD0(self, b, a, &r);
    return 1;
}
