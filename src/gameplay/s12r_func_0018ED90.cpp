#include "common.h"
struct CB { long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct SC {
    CB* pi;
    SC() : pi(0) {}
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
    SC& operator=(const SC& r) {
        CB* t = r.pi;
        if (t != pi) { if (t != 0) t->add(); if (pi != 0) pi->release(); pi = t; }
        return *this;
    }
};
struct SP { void* px; SC pn; SP() : px(0) {} };
struct Obj { char p0[0x380]; u8 x380; char p381[0x4B4 - 0x381]; SP a[4]; SP b[4]; };
extern "C" SP func_0018ED90(Obj* o, s32 k) {
    SP r;
    if (o->x380) {
        switch (k) {
        case 0: r = o->b[0]; break;
        case 1: r = o->b[1]; break;
        case 2: r = o->b[2]; break;
        case 3: r = o->b[3]; break;
        }
    } else {
        switch (k) {
        case 0: r = o->a[0]; break;
        case 1: r = o->a[1]; break;
        case 2: r = o->a[2]; break;
        case 3: r = o->a[3]; break;
        }
    }
    return r;
}
