#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9C90(void);
extern "C" void func_0016FF70(void* self, C_0084A2C0* t);
extern "C" s32 func_001F9CA0(void* self) {
    C_0084A2C0 t = func_001F9C90();
    func_0016FF70(self, &t);
    return 0;
}
