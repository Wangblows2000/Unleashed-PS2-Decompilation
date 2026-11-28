// Family template: member returning a copy of string s with every ' ' replaced by the one-character string
// D_@A2@ (TENTATIVE): t = s (string copy constructor func_@A0@); while ((i = find-like func_@A3@(&t, ' ', 0))
// != npos) t.replace(i, 1, D_@A2@, D_@A2@ + 1) (the w16 replace func_@A4@, by-value tag); return t (copy
// into the hidden result, then ~t through func_@A1@). The string class is CO_@A0@_@A1@ (out-of-line copy
// constructor and destructor).
// SYMBOL: func_@SELF@
#include "common.h"
struct W16FwdTag2 {
    W16FwdTag2() {}
};
struct CO_@A0@_@A1@ {
    u32 w[3];
    CO_@A0@_@A1@(const CO_@A0@_@A1@& o);
    ~CO_@A0@_@A1@();
};
extern "C" char D_@A2@[];
extern "C" s32 func_@A3@(CO_@A0@_@A1@* s, char c, u32 pos);
extern "C" CO_@A0@_@A1@* func_@A4@(CO_@A0@_@A1@* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag2 tag);
struct W16Owner_@SELF@;
extern "C" CO_@A0@_@A1@ func_@SELF@(W16Owner_@SELF@* self, const CO_@A0@_@A1@& s) {
    CO_@A0@_@A1@ t(s);
    for (;;) {
        s32 i = func_@A3@(&t, ' ', 0);
        if (i == -1) break;
        func_@A4@(&t, i, 1, D_@A2@, D_@A2@ + 1, W16FwdTag2());
    }
    return t;
}
