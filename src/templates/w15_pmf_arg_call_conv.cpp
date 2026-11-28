// Family template: method binder thunk. Takes a pointer to member function by value (MW passes the 12-byte PMF
// by address and the callee copies it to its frame), converts the two remaining arguments with func_@A0@ and
// calls (self->*m)(converted) through __ptmf_scall; returns 0. Register evidence: self in $a0 kept in $s0, PMF
// copied from $a1 with three lwc1/swc1, $a2/$a3 forwarded, result passed as the member's first argument.
// Roles TENTATIVE (looks like a script/message binding helper); names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15_PMF_ARG_CALL_CONV
#define DEF_W15_PMF_ARG_CALL_CONV
struct W15BindObj {};
typedef void (W15BindObj::*W15BindMethod)(s32);
#endif
extern "C" s32 func_@A0@(void* a, void* b);
extern "C" s32 func_@SELF@(W15BindObj* self, W15BindMethod m, void* a, void* b) {
    (self->*m)(func_@A0@(a, b));
    return 0;
}
