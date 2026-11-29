#include "common.h"
extern "C" void func_001F94C0(void* a);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Res { C_0084A2C0 pos; C_0084A2C0 nrm; void* obj; char pad[0x3C - 0x24]; };
struct X { s32 v; };
extern "C" s32 D_00872F48;
extern "C" s32 D_00872FB8;
extern "C" s32 func_001ECFA0(s32 a);
extern "C" void func_00201E80(X* x, s32 v);
extern "C" s32 func_00201EA0(X* x, Res* r, void* a, void* b, s32 c);
extern "C" void* func_00201C00(void* o);
extern "C" void* func_0010BB70(void* o);
extern "C" void* func_001103A0();
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" s32 func_002E7F80(void* pos, void* nrm, void* a2, void* a3) {
    X x;
    func_00201E80(&x, func_001ECFA0(D_00872F48));
    Res r;
    if (func_00201EA0(&x, &r, a3, a2, D_00872FB8) && r.obj && func_00201C00(r.obj)) {
        if (func_0010BB70(func_00201C00(r.obj)) == func_001103A0()) {
            func_000DB420(pos, r.nrm);
            func_000DB420(nrm, r.pos);
            return 1;
        }
    }
    return 0;
}
