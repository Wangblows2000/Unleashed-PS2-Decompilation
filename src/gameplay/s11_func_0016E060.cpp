#include "common.h"
struct Q { char pad[0xD4]; u8 d4; u8 d5; u8 d6; };
struct R { char pad[0x94]; f32 x; f32 y; };
extern "C" void func_001F9760(void* self, const char* s);
extern "C" R* func_0016E100(Q* q);
extern char D_007C2DD0[];
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const char* s) { func_001F9760(this, s); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_0016E060(Q* q) {
    if (!q->d4 || !q->d6) {
        return C_0084A2C0(D_007C2DD0);
    }
    f32 y = func_0016E100(q)->y;
    f32 x = func_0016E100(q)->x;
    return C_0084A2C0(x, y, 0.0f);
}
