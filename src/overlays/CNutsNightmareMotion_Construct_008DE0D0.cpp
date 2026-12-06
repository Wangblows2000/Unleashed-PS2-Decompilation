/* t10: ENM_NIGH 0x008DE0D0, 84 bytes. Constructor: base constructor, own vtable at +8, two 8-word arrays cleared; roles TENTATIVE. */
#include "common.h"
class CC_002A34D0 {
public:
    char pad[8];
    virtual void v0();
    CC_002A34D0();
};
class CNutsNightmareMotion : public CC_002A34D0 {
public:
    s32 a[8];
    s32 b[8];
    CNutsNightmareMotion();
    virtual void v0();
};
CNutsNightmareMotion::CNutsNightmareMotion() {
    for (int k = 0; k < 8; k++) {
        a[k] = 0;
        b[k] = 0;
    }
}
