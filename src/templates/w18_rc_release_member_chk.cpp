// Family template: if (this->unk@N0@) { func_@A0@(this, this->unk@N1@); release the intrusive-refcounted object at
// +@N0@ (u16 at +4; s16 count at +6; deleting virtual destructor at vtable slot 0); this->unk@N0@ = 0; }. TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct RC_@SELF@ { virtual ~RC_@SELF@() {} u16 unk4; s16 unk6; };
struct O_@SELF@ { u8 unk0[@N0@]; RC_@SELF@* unkP; };
extern "C" void func_@A0@(O_@SELF@*, s32);
extern "C" void func_@SELF@(O_@SELF@* s) {
    if (s->unkP) {
        func_@A0@(s, *(s32*)((u8*)s + @N1@));
        RC_@SELF@* p = s->unkP;
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) delete p;
        }
        s->unkP = 0;
    }
}
