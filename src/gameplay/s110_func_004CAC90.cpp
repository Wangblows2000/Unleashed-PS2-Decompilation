#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" char D_007C2DD0[];
extern "C" char* func_00170A40();
extern "C" void func_0016E840(void*, void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" CVector func_00183720(void*);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" void func_001834F0(void*, const CVector&, f32);
extern "C" void func_001733F0(void*);
extern "C" void func_004CAC90(void* self) {
    char* s = func_00170A40();
    func_0016E840(s, D_007C2DD0);
    func_001873A0(s, func_0017F480(s), 0.0f);
    {
    CVector a = func_00183720(s);
    CVector b = func_0016FF70(a);
    CVector c = func_0016F6D0(b, 10.0f);
    func_001834F0(s, c, func_0017F480(s));
    }
    func_001733F0(self);
}
