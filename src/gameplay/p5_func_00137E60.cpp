#include "common.h"

class RefBase {
public:
    virtual void v0();
    virtual void Release();
};
class RefCounted : public RefBase {
public:
    u32 ref;
};
union ObjVal {
    f32 f;
    RefCounted* p;
};
struct ObjPtr {
    u32 type;
    ObjVal val;
    void init() { type = 0x01000001; val.p = 0; }
    ObjPtr& operator=(const ObjPtr& o) {
        u32 ot = type;
        ObjVal ov = val;
        val = o.val;
        type = o.type;
        if (type & 0x08000000) val.p->ref++;
        if (ot & 0x08000000) {
            if (--ov.p->ref == 0) ov.p->Release();
        }
        return *this;
    }
};
struct Pair {
    u32 x;
    ObjPtr a;
    ObjPtr b;
};

extern "C" Pair* func_00137E60(Pair* self, const Pair* o)
{
    self->a.init();
    self->b.init();
    self->x = o->x;
    self->b = o->b;
    self->a = o->a;
    return self;
}
