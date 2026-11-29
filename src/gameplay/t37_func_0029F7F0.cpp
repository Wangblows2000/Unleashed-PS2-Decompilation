#include "common.h"
struct V3 { f32 x, y, z; };
class B0 { public: s32 a, b, c, d, e, f; virtual void v0(); };
class T : public B0 { public: V3 v; s32 g; };
extern "C" T* func_0029F7F0(T* dst, const T* src) {
    *dst = *src;
    return dst;
}
