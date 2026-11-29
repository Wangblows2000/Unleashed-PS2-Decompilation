#include "common.h"
class H {
public:
    virtual ~H();
    u16 f4;
    s16 f6;
};
struct T { char p[0x394]; H* h[4]; };
extern "C" void func_0017A990(T*);
extern "C" void func_001952D0();
extern "C" void func_002030D0();
extern "C" void func_001972B0();
extern "C" void func_0019DAB0();
extern "C" void func_00198740();
extern "C" void func_002043D0();
extern "C" void func_001A1D80();
extern "C" void func_001CA4D0(T*);
static inline void rel(H*& p) {
    H* q = p;
    if (q) {
        if (q->f4) {
            if (--q->f6 == 0) delete q;
        }
        p = 0;
    }
}
extern "C" void func_001BFB80(T* t) {
    func_0017A990(t);
    func_001952D0();
    func_002030D0();
    func_001972B0();
    func_0019DAB0();
    func_00198740();
    func_002043D0();
    func_001A1D80();
    func_001CA4D0(t);
    rel(t->h[0]);
    rel(t->h[1]);
    rel(t->h[2]);
    rel(t->h[3]);
}
