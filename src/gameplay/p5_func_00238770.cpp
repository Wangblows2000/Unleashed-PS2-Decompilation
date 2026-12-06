#include "common.h"
class CVector { public: float x, y, z; virtual ~CVector() {} };
extern "C" long D_0086FF98;
extern "C" CVector func_000ED2F0(const CVector* a, const CVector* b);
extern "C" float func_001F93A0(const CVector* v);
extern "C" float func_001F96E0(const CVector* a, const CVector* b);
extern "C" void* func_00688688(float f);
extern "C" int func_00539590(void* p, long q);
extern "C" float func_00238770(void* self, const CVector* a, const CVector* b, const CVector* c) {
    CVector d = func_000ED2F0(b, a);
    if (func_00539590(func_00688688(func_001F93A0(&d)), D_0086FF98)) {
        return 0.0f;
    }
    CVector e = func_000ED2F0(c, a);
    func_001F96E0(&d, &e);
    func_001F96E0(&d, &d);
    func_001F93A0(&d);
    float dd = func_001F96E0(&d, &d);
    float r = func_001F96E0(&d, &e) / dd;
    float m = (1.0f < r) ? 1.0f : r;
    return (0.0f > m) ? 0.0f : m;
}
