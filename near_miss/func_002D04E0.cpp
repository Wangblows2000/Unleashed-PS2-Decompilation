// near miss: 12/22, tag byte read via computed sp+0x1C pointer not reproduced
#include "common.h"
struct W16TStrShort { u8 is_long : 1; u8 size : 7; };
struct W16TStr {
    union { W16TStrShort s; u32 w0; };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
};
struct It { const char* p; };
struct W16FwdTag { W16FwdTag() {} };
extern "C" W16TStr* func_000DCE20(W16TStr* self, u32 pos, u32 n1, It first, It last, W16FwdTag tag);
extern "C" void func_002D04E0(W16TStr* self, It first, It last) {
    func_000DCE20(self, self->size(), 0, first, last, W16FwdTag());
}
