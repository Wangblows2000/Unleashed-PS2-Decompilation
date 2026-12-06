#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_003D8780(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" int func_001F81F0(const CVector&, f32);
extern "C" void GimSonicJumpSelector_SendMsgHitJumpSelector(void*);
extern "C" void func_00400180(void*, int);
extern "C" void func_003D87C0(void*, int);
extern "C" void func_003D8750(void*);
extern "C" void func_003FF5C0(char* s) {
    if (func_003D8780(s + 0x218) == 0) {
        if (func_001F81F0(func_001F9D00(s + 0xC0), 0.5f)) {
            GimSonicJumpSelector_SendMsgHitJumpSelector(s);
            func_00400180(s, 1);
            func_003D87C0(s + 0x218, 0);
            func_003D8750(s + 0x218);
            s[0x228] = 1;
            s[0x229] = 0;
        }
    }
}
