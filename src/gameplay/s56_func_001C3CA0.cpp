#include "common.h"
extern "C" void* func_001C57E0(void* a);
extern "C" int CPlayerSpeedContext_Request2DPath(void* a, f32 f);
extern "C" void func_001E5890(void* a, f32 f);
extern "C" int func_00184920(void* a);
extern "C" void func_001C3E20(void* a, int b, int c, int d, f32 f);
extern "C" int func_001C3CA0(void* self, int b, int c, f32 f) {
    void* o = func_001C57E0(self);
    if (b) {
        if (!CPlayerSpeedContext_Request2DPath(o, 20.0f)) return 0;
    }
    func_001E5890(o, 1.0f);
    if (c == 0) {
        if (func_00184920(o)) return 1;
    }
    func_001C3E20(self, 1, 1, (c != 0) ^ 1, f);
    return 1;
}
