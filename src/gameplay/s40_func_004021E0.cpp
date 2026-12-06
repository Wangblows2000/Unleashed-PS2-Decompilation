#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern "C" int func_001F81F0(const CVector&, f32);
extern "C" void GimSonicReactionPlate_SendMsgHitReactionPlate(void*);
extern "C" void func_004026E0(void*);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_004021E0(char* s) {
    if (*(u8*)(s + 0x220) != 5) {
        if (func_001F81F0(func_001F9D00(s + 0xC0), *(f32*)(s + 0x228))) {
            GimSonicReactionPlate_SendMsgHitReactionPlate(s);
            func_004026E0(s);
            if (*(u8*)(s + 0x220) == 0) {
                func_003D83D0(s + 0x1F8, 0.0f);
                func_003D84C0(s + 0x1F8, 1.0f);
            }
            *(u8*)(s + 0x221) = 1;
            *(u8*)(s + 0x222) = 0;
        }
    }
}
