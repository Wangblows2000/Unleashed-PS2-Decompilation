#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_001835D0(void*);
extern "C" f32 func_001F9300(void*, const CVector&);
extern "C" CVector func_0016F6E0(f32, const CVector&);
extern "C" CVector func_000ED2F0(void*, const CVector&);
extern "C" f32 func_0018AE20(void*);
extern "C" void func_0018AC00(void*, const CVector&, f32);
extern "C" void func_0018AB60(char* self) {
    CVector t3 = func_0016F6E0(func_001F9300(self + 0x640, func_001835D0(self)), func_001835D0(self));
    CVector t4 = func_000ED2F0(self + 0x640, t3);
    func_0018AC00(self, t4, func_0018AE20(self));
}
