// Family template: virtual call (slot 10) on the object at +@N0@ with the byte at +16 of the second argument; returns 1.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19T_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10(u8 v);
};
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    (*(W19T_@SELF@**)(self + @N0@))->unk_v10(*(u8*)(b + 16));
    return 1;
}
