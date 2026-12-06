#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct H317550 { char pad[4]; s32 v; };
extern "C" CVector func_0016F6D0(s32);
extern "C" void CVectorSq_Construct4(void*, void*);
extern "C" s32 func_00317550(void* self, H317550* a) {
    CVector t = func_0016F6D0(a->v);
    CVectorSq_Construct4(self, &t);
    return 0;
}
