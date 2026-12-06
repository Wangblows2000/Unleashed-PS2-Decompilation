#include "common.h"
struct RcObj { s64 count; };
struct RcRef { s32 a; RcObj* obj; };
extern "C" RcRef* func_001681B0(RcRef* self, const RcRef* other) {
    s32 a = *(volatile s32*)&other->a;
    RcObj* o = *(RcObj* volatile*)&other->obj;
    self->a = a;
    self->obj = o;
    if (o) o->count++;
    return self;
}
