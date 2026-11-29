#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" void func_0016E880(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016E680(void*);
extern "C" C_0084A2C0 func_00184270(void*);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0*);
extern "C" f32 func_001F9300(const C_0084A2C0*, const C_0084A2C0&);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" f32 func_0067AFC8(f32);
extern "C" void func_00183F10(void*);
extern "C" f32 func_001F93A0(void*);
extern "C" void func_00178640(void*, s32);
extern "C" f32 D_00872E4C;
extern "C" f32 D_008700EC;
struct T18B3C0 {
    char pad0[0x114];
    void* p114;
    char pad118[0x120 - 0x118];
    char o120[0x190 - 0x120];
    char o190[0x3CC - 0x190];
    u8 b3CC;
    char pad3CD[0x464 - 0x3CD];
    u8 b464;
};
static inline f32 getparam(T18B3C0* s, s32 id) {
    s32 k;
    f32 v;
    if (func_00167510(s->p114, &k, &v, id)) {
        return v * func_00167660(k);
    }
    return D_00872E4C;
}
static inline f32 limit(T18B3C0* s) {
    return func_0067AFC8(D_008700EC * getparam(s, 0xC));
}
extern "C" s32 func_0018B3C0(T18B3C0* s) {
    C_0084A2C0 a;
    func_0016E880(s, &a);
    C_0084A2C0 b;
    if (s->b3CC) {
        func_000DB420(&b, func_0016E680(s));
    } else {
        func_000DB420(&b, func_00184270(s));
    }
    bool r = func_001F9300(&b, func_001F93C0(&a)) < limit(s);
    if (r) {
        f32 p2 = getparam(s, 10);
        if (s->b464) func_00183F10(s);
        if (func_001F93A0(s->o190) > p2) {
            func_00178640(s->o120, 0);
            return 1;
        }
    }
    return 0;
}
