#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" char* D_00870BB8;
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V3;
class CO_000DCC90_000D2760 {
public:
    u32 w[3];
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
struct Self {
    char pad0[0x114];
    int f114;
    char pad118[0x130 - 0x118];
    V3 f130;
    char pad140[0x190 - 0x140];
    V3 f190;
    V3 f1A0;
    char pad1B0[0x464 - 0x1B0];
    u8 f464;
    u8 f465;
};
extern "C" V3 func_00185EE0(Self* s);
extern "C" V3 func_0016F6D0(f32 k, const V3& v);
extern "C" void func_001F92E0(V3* d, const V3* s);
extern "C" V3 func_000ED300(const V3* a, const V3* b);
extern "C" V3 func_000DB420(const V3* a, const V3* b);
extern "C" void func_0016E760(Self* s, const CO_000DCC90_000D2760& str);
static inline f32 Param(Self* self, int id) {
    int a; f32 b;
    if (func_00167510(self->f114, &a, &b, id)) return b * func_00167660(a);
    return D_00872E4C;
}
extern "C" void func_0018A630(Self* self) {
    V3 v = func_0016F6D0(Param(self, 0x36), func_00185EE0(self));
    func_001F92E0(&v, &V3(0.0f, Param(self, 0x35), 0.0f));
    if (self->f465) {
        func_000DB420(&self->f130, &func_000ED300(&self->f190, &self->f1A0));
        self->f465 = 0;
        self->f464 = 0;
    }
    func_001F92E0(&self->f130, &v);
    self->f464 = 1;
    func_0016E760(self, CO_000DCC90_000D2760(D_00870BB8));
}
