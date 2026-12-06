#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct R { CVector a; CVector b; int hit; };
extern "C" CVector func_0016DE60(char*);
extern "C" CVector func_001835D0(char*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" int func_00201EA0(int, R*, CVector*, CVector*, int);
extern "C" int func_00304070(char*);
extern "C" int func_003040C0(char*, int);
extern "C" int func_0018F540();
extern "C" int D_00872FAC;
static inline int get(char* s, int h) {
    if (h) {
        func_00304070(s + 0x570);
        if (func_003040C0(s + 0x570, h)) {
            if (!*(int*)(s + 0x5A4)) return func_0018F540();
            return *(int*)(s + 0x5A4);
        }
        return func_0018F540();
    }
    return 0;
}
extern "C" void func_00191E20(char* s) {
    CVector d = func_000ED300(func_0016DE60(s), func_0016F6D0(func_001835D0(s), 1.0f));
    CVector k = func_000ED300(func_0016DE60(s), func_0016F6D0(func_0016FF70(func_001835D0(s)), 1.0f));
    R r;
    if (func_00201EA0(*(int*)(s + 0x478), &r, &d, &k, D_00872FAC)) {
        *(int*)(s + 0x280) = get(s, r.hit);
    } else {
        *(int*)(s + 0x280) = 0;
    }
}
