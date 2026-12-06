#include "common.h"
struct W16FStrShort {
    u8 is_long : 1;
    u8 size : 7;
};
struct W16FStr {
    union {
        W16FStrShort s;
        u32 w0;
    };
    u32 size_;
    char* data;
    u32 size() const { return (w0 & 1) ? size_ : s.size; }
    void set1(char c) {
        char* p;
        if (w0 & 1) {
            p = data;
            size_ = 1;
        } else {
            s.size = 1;
            p = (char*)this + 1;
        }
        p[0] = c;
        p[1] = 0;
    }
};
struct W16FwdTag {
    W16FwdTag() {}
};
struct Ios00312190 {
    char pad[0x28];
    s64 width;
    char pad30[0x38 - 0x30];
    u16 flags;
};
extern "C" W16FStr* func_002CE8A0(W16FStr* self, u32 pos, u32 n1, u32 n2, char c);
extern "C" W16FStr* BasicString_ReplaceRange_Wrapper(W16FStr* self, u32 pos, u32 n1, const char* first, const char* last, W16FwdTag tag);
extern "C" void func_00312190(Ios00312190* io, char c, char fill, W16FStr* str) {
    s64 w = io->width;
    str->set1(c);
    if ((u16)(io->flags & 0x400) || w > 0) {
        char t = fill;
        BasicString_ReplaceRange_Wrapper(str, str->size(), 0, &t, &t + 1, W16FwdTag());
    }
    func_002CE8A0(str, str->size(), 0, (s32)w, c);
}
