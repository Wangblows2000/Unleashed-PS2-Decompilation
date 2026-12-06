#include "common.h"
struct Q { char pad[0xD4]; u8 d4; u8 d5; u8 d6; };
struct R { char pad[0x94]; f32 x; f32 y; };
extern "C" void func_001F9760(void* self, const char* s);
extern "C" R* func_0016E100(Q* q);
extern char D_007C2DD0[];
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const char* s) { func_001F9760(this, s); }
    virtual ~CVector() {}
};
extern "C" CVector func_0016E060(Q* q) {
    if (!q->d4 || !q->d6) {
        return CVector(D_007C2DD0);
    }
    f32 y = func_0016E100(q)->y;
    f32 x = func_0016E100(q)->x;
    return CVector(x, y, 0.0f);
}
