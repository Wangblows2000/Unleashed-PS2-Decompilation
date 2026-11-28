#include "common.h"
extern "C" unsigned int func_00680488();
class C_0084AE48 {
public:
    int a, b, c, d, e, f;
    int g, h, i, j;
    C_0084AE48();
    virtual void v0();
};
C_0084AE48::C_0084AE48() {
        a = 0; b = 0; c = 0; d = 0; e = 0; f = 0;
        h = 3;
        i = (func_00680488() & 0x7FFF) % 0xBB8;
        g = 0;
}
