#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} CVector() {} virtual ~CVector() {} };
struct Q16 { char b[16]; };
extern "C" u8 D_007C2DD0[];
extern "C" char* func_00170A40();
extern "C" CVector func_0016DE60(void*);
extern "C" CVector func_000ED2F0(void*, const CVector&);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" void func_001F8B20(Q16*, const CVector&, f32);
extern "C" void func_0016DF00(void*, const Q16&);
extern "C" void func_001832D0(void*, void*);
extern "C" CVector func_00183250(void*);
extern "C" f32 func_001640A0(void*);
extern "C" void func_00172120(void*, const CVector&, f32);
extern "C" void func_00187B60(void*);
extern "C" void func_00187980(void*);
extern "C" void func_00170090(void*);
extern "C" void func_00183F10(void*);
extern "C" void func_004C8090(char* self) {
    char* s0 = func_00170A40();
    CVector a = func_000ED2F0(s0 + 0x13C0, func_0016DE60(s0));
    f32 ang = func_0067B4B8(a.x, a.z);
    Q16 q;
    func_001F8B20(&q, CVector(0.0f, 1.0f, 0.0f), ang);
    func_0016DF00(s0, q);
    switch (*(int*)(s0 + 0x1430)) {
    case 0: func_001832D0(s0, self + 0x60); break;
    case 1: func_001832D0(s0, D_007C2DD0); break;
    case 2: break;
    }
    func_00172120(self, func_00183250(s0), func_001640A0(self));
    func_00187B60(s0);
    func_00187980(s0);
    func_00170090(self);
    func_00183F10(s0);
}
