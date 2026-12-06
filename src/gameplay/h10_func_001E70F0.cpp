#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016DE60(void* self);
extern "C" u8 func_001E7000(void* self, CVector* t, f32 f);
extern "C" u8 func_001E70F0(void* self, f32 f) {
    CVector t = func_0016DE60(self);
    return func_001E7000(self, &t, f);
}
