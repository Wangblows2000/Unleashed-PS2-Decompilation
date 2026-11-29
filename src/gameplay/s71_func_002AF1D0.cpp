#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" f32 D_008702AC;
extern "C" f32 D_008702C8;
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, void* b);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_00279C30(void* a, void* b);
extern "C" void func_0027CB40(void* a, void* b, void* c, void* d);
extern "C" void func_002AF1D0(char* self, C_0084A2C0* a, void* b, void* c) {
    func_000DB420(*(C_0084A2C0*)(self + 0x10), *a);
    C_0084A2C0 t90 = func_000ED300(*(C_0084A2C0*)(self + 0x10), func_0016F6D0(D_008702AC, b));
    func_00279C30(self + 0x30, &t90);
    func_000DB420(t90, func_000ED300(*(C_0084A2C0*)(self + 0x10), func_0016F6D0(D_008702C8, b)));
    func_0027CB40(self + 0x70, &t90, b, c);
}
