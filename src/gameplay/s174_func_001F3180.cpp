#include "common.h"
class UnkVirt_001F3180 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4(int k);
};
struct R { u8 b; R(u8 v) : b(v) {} };
extern "C" int func_001EF830(int self, int a, int b);
extern "C" R func_001F3180(int self, int x, int y, int z, UnkVirt_001F3180* o1, UnkVirt_001F3180* o2, int k1, int k2) {
    return R(func_001EF830(self, o1->v4(k1), o2->v4(k2)));
}
