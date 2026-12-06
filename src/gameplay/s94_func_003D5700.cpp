#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" { void func_001F94C0(void* p); void func_001F9760(void* p, void* q); }
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } CVector(void* s) { func_001F9760(this, s); } virtual ~CVector() {} };
extern "C" { void func_003D4EA0(void* t, void* a, void* b, const CVector& c); CVector func_001F9D00(void* p); s32 func_003D5500(void* a, void* b, void* c); }
extern "C" s32 func_003D5700(f32 r, void* self, void* q, void* src, void* a3) {
    CVector a(src);
    CVector b;
    CVector c;
    func_003D4EA0(&b, self, q, func_001F9D00(a3));
    a.x += r; a.y += r; a.z += r;
    return func_003D5500(&b, &a, a3);
}
