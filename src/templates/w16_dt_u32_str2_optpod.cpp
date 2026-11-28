// Family template: out-of-line destructor of CD_@SELF@ = {word; MSL string at +4; MSL string at +0x10;
// optional-like member at +0x20 {0x18-byte 8-aligned storage; flag holder at +0x18 whose destructor clears a set byte flag
// (two nested inline destructors, each with its own `this` check)}}; members destroyed in reverse order;
// deleting path calls operator delete. Layout read from the code; roles TENTATIVE (boost::optional<POD>-like).
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_W16_STR
#define DEF_W16_STR
struct W16Str {
    u32 w0;
    u32 w4;
    char* data;
    ~W16Str() {
        if (w0 & 1) operator delete(data);
    }
};
#endif
#ifndef DEF_W16_OPTFLAG
#define DEF_W16_OPTFLAG
struct W16Flag0 {
    u8 init;
    ~W16Flag0() {
        if (init) init = 0;
    }
};
struct W16Flag1 : W16Flag0 {
    ~W16Flag1() {}
};
struct W16OptPod {
    u64 storage[3];
    W16Flag1 flag;
};
#endif
struct CD_@SELF@ {
    u32 unk0;
    W16Str a;
    W16Str b;
    W16OptPod c;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
