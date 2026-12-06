#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9C90(void);
extern "C" void func_0016FF70(void* self, CVector* t);
extern "C" s32 func_001F9CA0(void* self) {
    CVector t = func_001F9C90();
    func_0016FF70(self, &t);
    return 0;
}
