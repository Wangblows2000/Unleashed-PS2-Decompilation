#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" char* func_00168CE0();
extern "C" C_0084A2C0 func_0016DE60(char* p);
extern "C" f32 func_0018A440(char* p);
extern "C" void func_00178640(char* p, s32 n);
extern "C" s32 func_0016FFC0() {
    char* p = func_00168CE0();
    bool b;
    {
        C_0084A2C0 v = func_0016DE60(p);
        b = v.y < func_0018A440(p);
    }
    if (b) {
        func_00178640(p + 0x120, 3);
        return 1;
    }
    return 1;
}
