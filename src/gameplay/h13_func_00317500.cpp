#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct H317500 { char pad[4]; s32 v; };
extern "C" C_0084A2C0 func_000ED2F0(s32, s32);
extern "C" void CVectorSq_Construct4(void*, void*);
extern "C" s32 func_00317500(void* self, H317500* a, H317500* b) {
    C_0084A2C0 t = func_000ED2F0(a->v, b->v);
    CVectorSq_Construct4(self, &t);
    return 0;
}
