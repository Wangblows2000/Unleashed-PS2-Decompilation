#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct T { f32 f[7]; };
extern "C" T D_007F3428[];
extern "C" int func_001F8410(void* a);
extern "C" CVector func_003D58D0(int a);
extern "C" CVector func_0016F6D0(const CVector& a, f32 b);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void func_003D5E80(char* self) {
    if (func_001F8410(self)) {
        *(f32*)(self + 0x218) = D_007F3428[*(int*)(self + 0x19C)].f[0];
    } else {
        *(f32*)(self + 0x218) = 1.0f;
    }
    func_000DB420(self + 0x220, func_0016F6D0(func_003D58D0(*(int*)(self + 0x19C)), *(f32*)(self + 0x218)));
}
