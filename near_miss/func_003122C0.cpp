// near miss: 13/22, tag byte loaded as lb 0x1C(sp) instead of addiu+lb 0(v0)
#include "common.h"
struct W16TStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16TStr {
    union {
        W16TStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct W16InTag {
    W16InTag() {}
};
struct W16FwdTag : W16InTag {
    W16FwdTag() {}
};
struct W16It {
    const char* p;
};
extern "C" W16TStr* func_000DCE20(W16TStr* self, u32 pos, u32 n1, W16It first, W16It last, W16InTag tag);
extern "C" W16TStr* func_003122C0(W16TStr* self, W16It first, W16It last) {
    u32 n = self->size();
    W16FwdTag t;
    return func_000DCE20(self, 0, n, first, last, t);
}
