#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" CVector func_0016F6E0(f32, void*);
extern "C" void func_000ED300(void*, CVector*, CVector*);
extern "C" int func_001F9510(void* self, void* b, void* c, f32 t) {
    CVector o1 = func_0016F6E0(1.0f - t, b);
    CVector o2 = func_0016F6E0(t, c);
    func_000ED300(self, &o1, &o2);
    return 0;
}
