#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
class RCB { public: virtual ~RCB(); virtual void Release() = 0; };
class RC : public RCB { public: u32 ref; };
union OV { RC* rc; s32 i; f32 f; };
struct OP {
    s32 type;
    OV val;
    OP(const OP& o) {
        type = o.type;
        val = o.val;
        if (type & 0x08000000) val.rc->ref++;
    }
    ~OP() {
        if ((type & 0x08000000) && (--val.rc->ref) == 0) val.rc->Release();
    }
};
extern "C" void* func_0013EAE0(void* p, u32 oldsize, u32 size);
struct Vec {
    OP* vals;
    u32 size;
    u32 allocated;
    void realloc_(u32 newsize) {
        newsize = (newsize > 0) ? newsize : 4;
        vals = (OP*)func_0013EAE0(vals, allocated * sizeof(OP), newsize * sizeof(OP));
        allocated = newsize;
    }
};
extern "C" void func_001179D0(Vec* v, u32 newsize, const OP& fill) {
    if (newsize > v->allocated) v->realloc_(newsize);
    if (newsize > v->size) {
        while (v->size < newsize) {
            new ((void*)&v->vals[v->size]) OP(fill);
            v->size++;
        }
    } else {
        for (u32 i = newsize; i < v->size; i++) {
            v->vals[i].~OP();
        }
        v->size = newsize;
    }
}
