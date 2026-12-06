#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct H3173C0 { char pad[4]; s32 v; };
extern "C" CVector func_000DB420(s32, s32);
extern "C" void* func_003173C0(void* self, H3173C0* a) {
    CVector t = func_000DB420(((H3173C0*)self)->v, a->v);
    return self;
}
