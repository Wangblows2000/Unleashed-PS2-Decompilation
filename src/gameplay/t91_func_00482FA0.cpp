#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" void* func_00168CE0(char* s);
extern "C" f32 func_0017F480(void* o);
extern "C" void func_001873A0(void* o, f32 a, f32 b);
extern "C" f32 func_00168CF0(char* s);
extern "C" V func_00183250(void* o);
extern "C" V func_000DB420(const V& a, const V& b);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_0016F6D0(const V& a, f32 f);
extern "C" V func_0016F6F0(const V& a, f32 f);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" void func_001832D0(void* o, const V& p);
extern "C" s32 CSonicPosturePluginForwardAutoRunQuickStep_vfunc02(char* s) {
    void* o = func_00168CE0(s);
    func_001873A0(o, func_0017F480(o), 0.0f);
    if (*(u8*)(s + 0x38)) {
        if (func_00168CF0(s) > *(f32*)(s + 0x30)) {
            V p = func_00183250(o);
            if (*(f32*)(s + 0x34) > *(f32*)(s + 0x30)) {
                func_000DB420(p, *(V*)(s + 0x40));
            } else {
                V d = func_000ED2F0(p, *(V*)(s + 0x40));
                func_000DB420(p, func_000ED300(*(V*)(s + 0x40), func_0016F6F0(func_0016F6D0(d, *(f32*)(s + 0x30) - *(f32*)(s + 0x34)), func_0017F480(o))));
            }
            func_001832D0(o, p);
        }
        *(f32*)(s + 0x34) = func_00168CF0(s);
    }
    return 1;
}
/* CSonicPosturePluginForwardAutoRunQuickStep_vfunc02 was func_00482FA0 (address 0x00482FA0); evidence: analysis/naming/names.csv */
