#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct T {
    char pad0[0x20]; char f20[0xA0]; char fC0[0xDC];
    f32 f19C, f1A0, f1A4; char f1A8[4]; int f1AC;
};
extern "C" int func_001F8300(CVector* v, void* p);
extern "C" SP Message_MsgSetRestartPoint_MakeSharedPtr(void* p);
extern "C" void func_0010BEE0(void* a, const char* n, int b, int c, SP sp);
extern "C" char D_00815010[];
extern "C" void GimCommonRestartCollision_CheckSendRestartPoint(T* t) {
    CVector v(t->f19C, t->f1A0, t->f1A4);
    if (func_001F8300(&v, t->fC0)) {
        if (t->f1AC == 0) {
            t->f1AC = 1;
            SP sp = Message_MsgSetRestartPoint_MakeSharedPtr(t->f1A8);
            func_0010BEE0(t->f20, D_00815010, 0x4B, 6, sp);
        }
    } else {
        t->f1AC = 0;
    }
}
/* GimCommonRestartCollision_CheckSendRestartPoint was func_004F5C80 (address 0x004F5C80); evidence: analysis/naming/names.csv */
