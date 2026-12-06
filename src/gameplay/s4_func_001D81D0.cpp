#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016DE60(void*);
extern "C" u8 func_001D8230(void*, CVector&, f32);
extern "C" u8 func_001D81D0(void* a, f32 v) {
    CVector t = func_0016DE60(a);
    return func_001D8230(a, t, v);
}
