#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" f32 D_00870188;
extern "C" CVector func_001F93C0(int);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_000ED300(void*, const CVector&);
extern "C" CVector func_00189370(int x, void* y, int z) {
    CVector a = func_001F93C0(z);
    CVector b = func_0016F6D0(a, D_00870188);
    return func_000ED300(y, b);
}
