// near miss: 47/61, first v.x compare not reloaded (orig reloads v.x)
#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct M3D5500 { char b[0x40]; };
extern "C" M3D5500 func_001F9E20(void*);
extern "C" C_0084A2C0 func_001DA790(const M3D5500&, void*);
extern "C" int func_003D5500(void* p, f32* b, void* m) {
    C_0084A2C0 v = func_001DA790(func_001F9E20(m), p);
    if (v.x < -b[0] || b[0] < v.x) return 0;
    if (v.y < -b[1] || b[1] < v.y) return 0;
    if (v.z < -b[2] || b[2] < v.z) return 0;
    return 1;
}
