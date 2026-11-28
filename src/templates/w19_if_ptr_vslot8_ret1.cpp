// Family template: `if (p) p->unk_v8(1); return 1;` (virtual destroy-style call, slot 8). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19P_@SELF@ {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual void unk_v3();
    virtual void unk_v4(); virtual void unk_v5(); virtual void unk_v6(); virtual void unk_v7();
    virtual void unk_v8(s32 f);
};
extern "C" s32 func_@SELF@(W19P_@SELF@* p) {
    if (p) p->unk_v8(1);
    return 1;
}
