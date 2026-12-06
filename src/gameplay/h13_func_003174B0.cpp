#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct H3174B0 { char pad[4]; s32 v; };
extern "C" CVector func_000ED300(s32, s32);
extern "C" void CVectorSq_Construct4(void*, void*);
extern "C" s32 func_003174B0(void* self, H3174B0* a, H3174B0* b) {
    CVector t = func_000ED300(a->v, b->v);
    CVectorSq_Construct4(self, &t);
    return 0;
}
