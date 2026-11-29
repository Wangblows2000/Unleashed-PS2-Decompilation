#include "common.h"
struct C_008621F8 {
    u32 unk0[3];
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
struct M40 { u32 w[16]; M40(const M40& o); };
extern "C" M40 func_001F8A30(void* p);
extern "C" C_008621F8 func_001F9C80(const M40& m);
extern "C" C_008621F8 func_002791F0(void* self);
extern "C" C_008621F8 func_008D0AE0(const C_008621F8& a, void* b);
extern "C" M40 func_001FA2C0(s32 ang);
extern "C" C_008621F8 func_008D5DE0(const M40& m, const C_008621F8& v);
extern "C" f32 func_001F96E0(const C_008621F8& a, const C_008621F8& b);
extern "C" u8 func_008F2380(u8* self) {
    if (*(s32*)(self + 0xAB8) == 0) return 0;
    C_008621F8 a = func_001F9C80(func_001F8A30(self + 0x530));
    C_008621F8 b = func_008D0AE0(func_002791F0(self), self + 0x520);
    M40 r = func_001FA2C0(0x2AAA);
    C_008621F8 c = func_008D5DE0(r, a);
    f32 d0 = func_001F96E0(a, b);
    return d0 >= func_001F96E0(a, c);
}
