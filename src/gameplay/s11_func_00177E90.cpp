#include "common.h"
class UnkVirt_00177E90 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
extern "C" void* func_00164070();
extern "C" s32 func_0016E260(void* p);
extern "C" s32 func_001856C0(void* p, s32 a);
extern "C" s32 func_001857D0(void* p, void* s);
extern "C" void func_00176D90(void* s);
extern "C" void func_00177E90(UnkVirt_00177E90* self) {
    void* p = func_00164070();
    if (func_0016E260(p)) self->v10();
    if (func_001856C0(p, 7) == 0) {
        if (func_001857D0(p, self)) return;
    }
    func_00176D90(self);
}
