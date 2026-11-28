#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct H3173C0 { char pad[4]; s32 v; };
extern "C" C_0084A2C0 func_000DB420(s32, s32);
extern "C" void* func_003173C0(void* self, H3173C0* a) {
    C_0084A2C0 t = func_000DB420(((H3173C0*)self)->v, a->v);
    return self;
}
