#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016DE60(void*);
extern "C" s32 func_001D8350(void*, s32, CVector*, s32);
extern "C" u8 func_001D82E0(void* self, s32 a, s32 b) {
    CVector t = func_0016DE60(self);
    return func_001D8350(self, a, &t, b);
}
