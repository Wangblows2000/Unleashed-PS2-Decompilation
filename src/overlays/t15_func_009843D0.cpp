#include "common.h"
struct It {
    void* p;
    It(void* q) : p(q) {}
    It(const It& o) : p(o.p) {}
};
struct CC_00991B60;
extern "C" It func_00991AC0(CC_00991B60*, It, It);
struct CC_00991B60 {
    s32 n0;
    s32 h4;
    void* w8;
    CC_00991B60();
    ~CC_00991B60() { func_00991AC0(this, It(w8), It(&h4)); }
};
struct S { u8 p0[0xB64]; void* wB64; };
extern "C" void func_001FD0F0(void*, CC_00991B60*, s32);
extern "C" s32 func_009843D0(S* s) {
    CC_00991B60 o;
    if (s->wB64 != 0) {
        func_001FD0F0(s->wB64, &o, 0);
        if (o.n0 == 0) return 0;
        return 1;
    }
    return 0;
}
