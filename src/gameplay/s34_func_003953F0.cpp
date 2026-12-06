#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* a);
extern char* D_00872F48;
extern "C" void func_003953F0(char* t) {
    f32 lim = *(f32*)(D_00872F48 + 0x168);
    CVector v = func_001F9D00(t + 0xC0);
    if (v.y <= lim) *(u16*)(t + 4) |= 1;
}
