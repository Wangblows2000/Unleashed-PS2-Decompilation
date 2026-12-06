#include "common.h"
class RC { public: virtual void v0(); virtual void Release(); u32 ref; };
union OV { f32 f; RC* p; };
#define REFD(t) ((t) & 0x08000000)
class OP {
public:
    u32 type;
    OV val;
    OP() { type = 0x01000001; val.p = 0; }
    ~OP() { if (REFD(type) && --val.p->ref == 0) val.p->Release(); }
    OP& operator=(const OP& o) {
        u32 ot = type;
        OV ov = val;
        val = o.val;
        type = o.type;
        if (REFD(type)) val.p->ref++;
        if (REFD(ot) && --ov.p->ref == 0) ov.p->Release();
        return *this;
    }
};
struct CM { OP val; OP attrs; };
extern "C" void func_00121370(CM*, s16);
inline void destroy(CM* p) { func_00121370(p, -1); }
inline void destroy(OP* p) { p->~OP(); }
template <class T> struct Vec {
    T* vals; u32 size; u32 alloc;
    void resize(u32 n, const T& fill = T()) {
        for (u32 i = n; i < size; i++) destroy(&vals[i]);
        size = n;
    }
};
extern "C" OP D_00872DC0;
struct Cls {
    char pad[0x18];
    RC* members;
    RC* base;
    Vec<CM> defaults;
    Vec<CM> methods;
    Vec<OP> metas;
    OP attributes;
};
#define OBJREL(o) { if (o) { (o)->ref--; if ((o)->ref == 0) (o)->Release(); (o) = 0; } }
extern "C" void SQClass_vfunc03(Cls* c) {
    c->attributes = D_00872DC0;
    c->defaults.resize(0);
    c->methods.resize(0);
    c->metas.resize(0);
    OBJREL(c->members);
    if (c->base) { OBJREL(c->base); }
}
/* SQClass_vfunc03 was func_001216D0 (address 0x001216D0); evidence: analysis/naming/names.csv */
