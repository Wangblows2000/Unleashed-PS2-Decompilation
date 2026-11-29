#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct C_008621F8 {
    u32 unk0[3];
    C_008621F8(const C_008621F8& s) { func_001F9760(this, &s); }
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
struct M40 { u32 w[16]; };
extern "C" M40 func_001F8A30(void* p);
extern "C" C_008621F8 func_001F9CA0(const M40& m);
extern "C" C_008621F8 func_008D0AE0(void* a, void* b);
extern "C" C_008621F8 func_001F93C0(C_008621F8 v);
inline const C_008621F8& id(const C_008621F8& x) { return x; }
extern "C" f32 func_001F96E0(const C_008621F8& a, const C_008621F8& b);
extern "C" u8 func_008F2030(u8* self) {
    C_008621F8 a = func_001F9CA0(func_001F8A30(self + 0x530));
    C_008621F8 r = func_001F93C0(id(func_008D0AE0(self + 0xAE0, self + 0x520)));
    return func_001F96E0(a, r) > 0.0f;
}
