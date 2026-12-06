#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void*);
extern s32 D_008735D4;
extern "C" void func_00401290(s32, u8, CVector*);
extern "C" void func_004026E0(u8* self) {
    CVector tmp = func_001F9D00(self + 0xC0);
    func_00401290(D_008735D4, self[0x220], &tmp);
}
