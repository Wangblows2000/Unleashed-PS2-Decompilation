#include "common.h"
class B47E520 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
};
extern "C" u8 D_00873814;
extern "C" void* D_00873800;
extern "C" void func_0047E520() {
    if (D_00873814 != 0) {
        if (D_00873800 != 0) {
            ((B47E520*)D_00873800)->v10();
        }
    }
}
