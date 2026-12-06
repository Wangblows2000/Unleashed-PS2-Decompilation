#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct R { C_0084A2C0 p; C_0084A2C0 n; int id; };
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_002BFBE0(char*, C_0084A2C0*, void*, C_0084A2C0*);
extern "C" void func_002BFCB0(char*, C_0084A2C0*, void*);
extern "C" int func_002021E0(int, R*);
extern "C" int func_00201C00(int);
extern "C" int func_0010BB70(int);
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" f32 CBoxCastColumn_vfunc00(char* s, C_0084A2C0* a, void* b) {
    R r;
    *(int*)(s + 0x20) = 0;
    C_0084A2C0 c;
    func_002BFBE0(s, a, b, &c);
    func_002BFCB0(s, &c, b);
    if (func_002021E0(*(int*)(s + 4), &r)) {
        *(int*)(s + 8) = func_0010BB70(func_00201C00(r.id));
        func_000DB420(*(C_0084A2C0*)(s + 0x10), r.n);
        *(int*)(s + 0x20) = r.id;
        C_0084A2C0 d = func_000ED2F0(*(C_0084A2C0*)(s + 0x10), *a);
        return func_001F93A0(d);
    }
    return 0.0f;
}
/* CBoxCastColumn_vfunc00 was func_002BFAB0 (address 0x002BFAB0); evidence: analysis/naming/names.csv */
