// Family template: if (this->unk@N0@ == -1) { m = D_@A0@->unk@N1@; if (m) { this->unk@N0@ = func_@A1@(m, @N2@);
// func_@A2@(m, this->unk@N0@, 1); } }  (allocate a slot id from a manager held by a $gp global). Roles TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
struct M_@SELF@;
struct G_@SELF@ { u8 unk0[@N1@]; M_@SELF@* unkM; };
struct O_@SELF@ { u8 unk0[@N0@]; s32 unkS; };
extern G_@SELF@* D_@A0@;
extern "C" s32 func_@A1@(M_@SELF@*, s32);
extern "C" void func_@A2@(M_@SELF@*, s32, s32);
extern "C" void func_@SELF@(O_@SELF@* s) {
    if (s->unkS == -1) {
        M_@SELF@* m = D_@A0@->unkM;
        if (m) {
            s->unkS = func_@A1@(m, @N2@);
            func_@A2@(m, s->unkS, 1);
        }
    }
}
