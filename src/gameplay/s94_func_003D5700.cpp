#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" { void func_001F94C0(void* p); void func_001F9760(void* p, void* q); }
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(void* s) { func_001F9760(this, s); } virtual ~C_0084A2C0() {} };
extern "C" { void func_003D4EA0(void* t, void* a, void* b, const C_0084A2C0& c); C_0084A2C0 func_001F9D00(void* p); s32 func_003D5500(void* a, void* b, void* c); }
extern "C" s32 func_003D5700(f32 r, void* self, void* q, void* src, void* a3) {
    C_0084A2C0 a(src);
    C_0084A2C0 b;
    C_0084A2C0 c;
    func_003D4EA0(&b, self, q, func_001F9D00(a3));
    a.x += r; a.y += r; a.z += r;
    return func_003D5500(&b, &a, a3);
}
