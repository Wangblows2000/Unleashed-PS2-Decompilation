#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct R { C_0084A2C0 a; C_0084A2C0 b; int hit; };
extern "C" C_0084A2C0 func_0016DE60(char*);
extern "C" C_0084A2C0 func_001835D0(char*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" int func_00201EA0(int, R*, C_0084A2C0*, C_0084A2C0*, int);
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
    C_0084A2C0 d = func_000ED300(func_0016DE60(s), func_0016F6D0(func_001835D0(s), 1.0f));
    C_0084A2C0 k = func_000ED300(func_0016DE60(s), func_0016F6D0(func_0016FF70(func_001835D0(s)), 1.0f));
    R r;
    if (func_00201EA0(*(int*)(s + 0x478), &r, &d, &k, D_00872FAC)) {
        *(int*)(s + 0x280) = get(s, r.hit);
    } else {
        *(int*)(s + 0x280) = 0;
    }
}
