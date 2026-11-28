#include "common.h"
class H2VCall6 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern H2VCall6* D_00872CAC;
extern "C" void func_000D0770(void);
extern "C" void func_000D0CD0(void) {
    func_000D0770();
    H2VCall6* p = D_00872CAC;
    if (p != 0) {
        p->v5();
    }
}
