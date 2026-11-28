#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60();
extern "C" f32 func_0018B640(char*);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00183E30(char* o) {
    C_0084A2C0 a = func_0016DE60();
    f32 d = *(f32*)(o + 0x4F8) - func_0018B640(o);
    C_0084A2C0 b(0.0f, d, 0.0f);
    C_0084A2C0 c = func_000ED300(a, b);
    return func_000ED300(c, *(C_0084A2C0*)(o + 0x520));
}
