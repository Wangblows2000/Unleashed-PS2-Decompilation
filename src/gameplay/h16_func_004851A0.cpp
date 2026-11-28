#include "common.h"
class B4851A0 { public: virtual void v0(); virtual void v1(); virtual void v2(f32 x); };
extern "C" f32 func_001F81C0(void* p);
extern "C" void func_004291C0(void* self, f32 x);
extern "C" void func_004851A0(u8* self, f32 f) {
    f32 r = func_001F81C0(*(void**)(self + 0x1B0));
    ((B4851A0*)(self + 0x210))->v2(r);
    func_004291C0(self, f);
}
