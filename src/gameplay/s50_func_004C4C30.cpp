#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" s32 func_001F8160(void* p);
extern "C" C_0084A2C0 func_001F9D00(void* in);
extern "C" s32 func_001F81F0(void* p, f32 f);
extern "C" void func_001F8130(void* p, s32 n);
extern "C" void func_004C4DE0(void* p, s32 n);
extern "C" void func_004C4C30(u8* self) {
    if (func_001F8160(*(void**)(self + 0x19C)) == 0) {
        self[0x265]++;
    } else {
        s32 r;
        {
            C_0084A2C0 t = func_001F9D00(self + 0xC0);
            r = func_001F81F0(&t, 1.0f);
        }
        if (r) {
            func_001F8130(*(void**)(self + 0x19C), 0);
            func_004C4DE0(self, 3);
            self[0x265]++;
        }
    }
}
