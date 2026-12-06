#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016DE60();
extern "C" CVector func_0016E6F0(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" void func_000ED300(void*, const CVector&, const CVector&);
extern "C" s32 func_001D7570(void* self, void* p) {
    CVector a = func_0016DE60();
    CVector b = func_0016E6F0(p);
    CVector c = func_001F93C0(b);
    CVector d = func_0016F6D0(c, 0.5f);
    func_000ED300(self, a, d);
    return 0;
}
