#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" CVector func_0016DE60();
extern "C" f32 func_0018B640(char*);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_00183E30(char* o) {
    CVector a = func_0016DE60();
    f32 d = *(f32*)(o + 0x4F8) - func_0018B640(o);
    CVector b(0.0f, d, 0.0f);
    CVector c = func_000ED300(a, b);
    return func_000ED300(c, *(CVector*)(o + 0x520));
}
