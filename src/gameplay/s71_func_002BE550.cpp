#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" V func_000DB420(const V& a, const V& b);
extern "C" V func_0016F6D0();
extern "C" V func_0016F6E0(const V& a, f32 f);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" V func_000ED2F0(const V& a, const V& b);
#define R(o) (*(V*)(s + (o)))
extern "C" void func_002BE550(char* s) {
    func_000DB420(R(0x170), func_000ED300(R(0x180), func_0016F6D0()));
    func_000DB420(R(0x1A0), func_000ED300(R(0x170), func_0016F6E0(R(0x160), *(f32*)(s + 0x1BC))));
    func_000DB420(R(0x190), func_000ED2F0(R(0x170), func_0016F6E0(R(0x160), *(f32*)(s + 0x1BC))));
}
