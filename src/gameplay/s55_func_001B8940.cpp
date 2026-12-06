#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void* func_00164070(void* a);
extern "C" s32 func_00182E40(void* a);
extern "C" CVector func_000DB420(void* a, CVector b);
extern "C" CVector func_001F9C90(s32 a);
extern "C" CVector func_001F9C80(s32 a);
extern "C" CVector func_001F9CF0(s32 a);
extern "C" void func_001B8940(void* self, void* a1, void* a2, void* a3) {
    func_00164070(self);
    s32 r = func_00182E40(func_00164070(self));
    func_000DB420(a2, func_001F9C90(r));
    func_000DB420(a3, func_001F9C80(r));
    func_000DB420(a1, func_001F9CF0(r));
}
