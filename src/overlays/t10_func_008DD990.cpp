/* t10: ENM_NIGH 0x008DD990, 156 bytes. Constructor: base constructor, own vtable at +8, two embedded vector members at +0x50 and +0x80, scalar fields and two small arrays cleared; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F94C0(void* v);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Sub {
    char pad[0x20];
    CVector_ENM_NIGH a;
    char pad2[0x20];
    CVector_ENM_NIGH b;
};
class CC_002A34D0 {
public:
    char pad[8];
    virtual void v0();
    CC_002A34D0();
};
class CNutsNightmareBattle : public CC_002A34D0 {
public:
    s32 c, d, e;
    s32 f[2];
    s32 g[2];
    s32 h, i;
    Sub sub;
    CNutsNightmareBattle();
    virtual void v0();
};
CNutsNightmareBattle::CNutsNightmareBattle() {
    c = 0;
    d = 0;
    e = 0;
    h = 0;
    i = 0;
    for (int k = 0; k < 2; k++) {
        f[k] = 0;
        g[k] = 0;
    }
}
