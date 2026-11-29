#include "common.h"
class UnkVirt_002BF470 { public: f32 x, y, z; virtual f32 v0(); };
extern "C" void func_002BF4F0(void*, int, int, int, f32);
extern "C" f32 func_002BF470(char* s, int a, int b) {
    f32 v = ((UnkVirt_002BF470*)(s + 0x190))->v0();
    if (v > 0.0f) {
        func_002BF4F0(s, a, b, *(int*)(s + 0x1B0), v);
        return *(f32*)(s + 0x180);
    }
    return 0.0f;
}
