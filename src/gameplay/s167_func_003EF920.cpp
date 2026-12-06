#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* p);
extern "C" void func_003D36F0(u16 id, CVector* v);
extern "C" void func_003EF920(char* s) {
    CVector t = func_001F9D00(s + 0xC0);
    func_003D36F0(*(u16*)(s + 0x1E6), &t);
}
