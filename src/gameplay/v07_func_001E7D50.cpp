#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 CV;
extern "C" CV func_000DB420(CV*, const void*);
extern "C" CV func_000ED2F0(const void*, const CV*);
extern "C" CV func_001F93C0(const CV*);
extern "C" CV func_001F9310(const CV*, const CV*);
extern "C" f32 func_001F9300(const CV*, const CV*);
struct S { char pad[0x12B0]; char* p; };
extern "C" int func_001E7D50(S* self, const CV* q)
{
    if (self->p) {
    for (int i = 0; i < 6; i++) {
        CV a;
        CV b;
        CV c;
        func_000DB420(&b, self->p + i * 0x40);
        func_000DB420(&a, &func_001F93C0(&func_001F9310(&func_001F93C0(&func_000ED2F0(self->p + i * 0x40 + 0x10, &b)),
                                                         &func_001F93C0(&func_000ED2F0(self->p + i * 0x40 + 0x20, &b)))));
        func_000DB420(&c, &func_001F93C0(&func_000ED2F0(q, &b)));
        if (func_001F9300(&a, &c) < 0.0f) return 0;
        func_000DB420(&b, self->p + i * 0x40 + 0x20);
        func_000DB420(&a, &func_001F93C0(&func_001F9310(&func_001F93C0(&func_000ED2F0(self->p + i * 0x40 + 0x10, &b)),
                                                         &func_001F93C0(&func_000ED2F0(self->p + i * 0x40 + 0x30, &b)))));
        func_000DB420(&c, &func_001F93C0(&func_000ED2F0(q, &b)));
        if (func_001F9300(&a, &c) < 0.0f) return 0;
    }
    return 1;
    }
    return 0;
}
