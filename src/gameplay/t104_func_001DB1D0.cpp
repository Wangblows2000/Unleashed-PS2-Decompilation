#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class Cnt { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP {
    void* p; Cnt* volatile c;
    SP() {}
    SP(const SP& o) : p(o.p) { Cnt* t = o.c; c = t; if (t) ++c->use; }
    ~SP() { Cnt* s = c; if (s) { if (--s->use == 0) { s->dispose(); if (--s->weak == 0) s->destroy(); } } }
};
extern "C" SP func_001DC820(void* s);
extern "C" s32 func_00182E50(void* s);
extern "C" SP func_00184820(void* s);
extern "C" SP func_001847F0(void* s);
extern "C" void func_002383A0(void* p, CVector* v, void* c, void* b);
extern "C" s32 func_001DB1D0(void* self, void* b, void* c) {
    CVector v;
    void* p = func_001DC820(self).p;
    if (p == 0) {
        if (!func_00182E50(self)) p = func_00184820(self).p;
        else p = func_001847F0(self).p;
    }
    if (p) {
        func_002383A0(p, &v, c, b);
        return 1;
    }
    return 0;
}
