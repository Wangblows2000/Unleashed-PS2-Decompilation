// Family template: lazily creates an object held by a boost::shared_ptr member at +@N0@ and returns its raw pointer:
// if (m.get()) return m.get(); m.reset(new T()); if (m.get()) m->Init(arg); return m.get(). T (sizeof @N1@) has an
// out-of-line constructor CC_@A0@; reset(p) is boost's this_type(p).swap(*this) with every piece out of line:
// shared_ptr<T>(T*) @A1@, swap @A2@, ~shared_ptr @A3@ (MW flag -1); Init = func_@A4@(T*, arg). The shared_ptr
// class is named after its constructor and destructor (CO_<ctor>_<dtor>); swap is written as a plain call.
// Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct CC_@A0@ {
    u8 unk[@N1@];
    CC_@A0@();
};
struct CO_@A1@_@A3@ {
    CC_@A0@* px;
    void* pn;
    CO_@A1@_@A3@(CC_@A0@* p);
    ~CO_@A1@_@A3@();
};
extern "C" {
void func_@A2@(CO_@A1@_@A3@* self, CO_@A1@_@A3@* other);
void func_@A4@(CC_@A0@* self, void* arg);
}
struct W13LazyHolder_@SELF@ {
    u8 unk0[@N0@];
    CO_@A1@_@A3@ m;
};
extern "C" CC_@A0@* func_@SELF@(W13LazyHolder_@SELF@* self, void* arg) {
    if (self->m.px) return self->m.px;
    {
        CO_@A1@_@A3@ tmp(new CC_@A0@());
        func_@A2@(&tmp, &self->m);
    }
    if (self->m.px) func_@A4@(self->m.px, arg);
    return self->m.px;
}
