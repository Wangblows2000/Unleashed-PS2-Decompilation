#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016FF70(void*);
extern "C" void func_003177C0(void*, const C_0084A2C0&);
extern "C" s32 func_00317460(void* self, char* o) {
    func_003177C0(self, func_0016FF70(*(void**)(o + 4)));
    return 0;
}
