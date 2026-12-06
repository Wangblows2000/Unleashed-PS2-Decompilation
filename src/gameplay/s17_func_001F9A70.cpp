#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" f32 func_001F9300(void*, void*);
extern "C" CVector func_0016F6E0(f32, void*);
extern "C" CVector func_0016F6D0(f32, CVector*);
extern "C" CVector func_000ED2F0(void*, CVector*);
extern "C" CVector func_000DB420(void*, CVector*);
extern "C" void func_001F9A70(void* a, void* b, void* c) {
    CVector o3 = func_0016F6E0(func_001F9300(b, c), c);
    CVector o2 = func_0016F6D0(2.0f, &o3);
    CVector o1 = func_000ED2F0(b, &o2);
    CVector o0 = func_000DB420(a, &o1);
}
