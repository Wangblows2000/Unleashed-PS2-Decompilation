#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" CVector func_000DB420(int, int);
extern void* D_00872F48;
extern "C" void func_003D9BE0(void* a0, u8* obj) {
    func_000DB420((int)obj, (int)((u8*)D_00872F48 + 0xD0));
    *(f32*)(obj + 0x4) = *(f32*)(obj + 0x4) + 1.0f;
}
