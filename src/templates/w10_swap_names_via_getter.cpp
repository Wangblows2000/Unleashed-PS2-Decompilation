// Family template: func_@A0@(&this->unk@N0@, this->unk@N1@) (name-like class C_@A2@ assigned, copy discarded);
// then func_@A0@(&this->unk@N1@, func_@A1@(this)) where func_@A1@ returns a C_@A2@ by value. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A2@ {
    u32 unk0[3];
    virtual ~C_@A2@() {}
    virtual void unk_v1();
};
extern "C" C_@A2@ func_@A0@(void* dst, const C_@A2@& src);
extern "C" C_@A2@ func_@A1@(u8* self);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + @N0@, *(C_@A2@*)(self + @N1@));
    func_@A0@(self + @N1@, func_@A1@(self));
}
