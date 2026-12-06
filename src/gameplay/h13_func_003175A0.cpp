#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct H3175A0 { char pad[4]; s32 v; };
extern "C" C_0084A2C0 func_0016F6F0(s32);
extern "C" void CVectorSq_Construct4(void*, void*);
extern "C" s32 func_003175A0(void* self, H3175A0* a) {
    C_0084A2C0 t = func_0016F6F0(a->v);
    CVectorSq_Construct4(self, &t);
    return 0;
}
