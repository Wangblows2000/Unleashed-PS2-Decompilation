#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct R { CVector p; CVector n; int id; };
extern "C" CVector func_000DB420(const CVector&, const CVector&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" void func_002BFBE0(char*, CVector*, void*, CVector*);
extern "C" void func_002BFCB0(char*, CVector*, void*);
extern "C" int func_002021E0(int, R*);
extern "C" int func_00201C00(int);
extern "C" int func_0010BB70(int);
extern "C" f32 func_001F93A0(const CVector&);
extern "C" f32 CBoxCastColumn_vfunc00(char* s, CVector* a, void* b) {
    R r;
    *(int*)(s + 0x20) = 0;
    CVector c;
    func_002BFBE0(s, a, b, &c);
    func_002BFCB0(s, &c, b);
    if (func_002021E0(*(int*)(s + 4), &r)) {
        *(int*)(s + 8) = func_0010BB70(func_00201C00(r.id));
        func_000DB420(*(CVector*)(s + 0x10), r.n);
        *(int*)(s + 0x20) = r.id;
        CVector d = func_000ED2F0(*(CVector*)(s + 0x10), *a);
        return func_001F93A0(d);
    }
    return 0.0f;
}
/* CBoxCastColumn_vfunc00 was func_002BFAB0 (address 0x002BFAB0); evidence: analysis/naming/names.csv */
