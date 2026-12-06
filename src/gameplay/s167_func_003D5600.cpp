#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_000ED2F0(void* y, void* x);
extern "C" f32 func_001F93A0(CVector* p);
extern "C" int func_003D5600(void* x, void* y, f32 v) {
    CVector t = func_000ED2F0(y, x);
    if (func_001F93A0(&t) > v) return 0; return 1;
}
