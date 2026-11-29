#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" s32 func_001856C0(void* s, s32 n);
extern "C" void func_001856D0(void* s, s32 n);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" f32* func_0016EF40(void* s);
extern "C" C_0084A2C0 func_00192080(void* s);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& v, f32 f);
extern "C" C_0084A2C0 D_007C2DD0;
struct O1D7A50 { char pad[0x450]; char m450[0x10]; f32 f460; };
extern "C" void func_001D7A50(O1D7A50* self) {
    if (!func_001856C0(self, 0x49)) {
        func_001856D0(self, 0x49);
        func_000DB420(self->m450, D_007C2DD0);
        self->f460 = 0.0f;
    }
    f32* r = func_0016EF40(self);
    self->f460 = self->f460 + *r;
    C_0084A2C0 p = func_00192080(self);
    func_000DB420(self->m450, func_0016F6F0(p, *r));
}
