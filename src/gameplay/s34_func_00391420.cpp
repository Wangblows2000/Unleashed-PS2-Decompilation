#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_00164070();
extern "C" void* func_00188B40(void* a);
extern "C" C_0084A2C0 func_0016F6D0(void* a, f32 f);
extern "C" void func_00183560(void* a, void* b);
extern "C" void func_003910F0(void* a);
extern f32 D_008700B0;
extern "C" void func_00391420(void* t) {
    void* s = func_00164070();
    {
        C_0084A2C0 o = func_0016F6D0(func_00188B40(s), D_008700B0);
        func_00183560(s, &o);
    }
    func_003910F0(t);
}
