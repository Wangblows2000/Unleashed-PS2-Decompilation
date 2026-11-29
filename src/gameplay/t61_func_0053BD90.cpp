#include "common.h"
struct Str {
    union { u32 cap; struct { u8 l : 1; u8 sz : 7; } b; };
    u32 size;
    char* data;
    bool is_short() const { return !(cap & 1); }
    u32 len() const { return is_short() ? b.sz : size; }
    const char* ptr() const { return is_short() ? (const char*)this + 1 : data; }
    const char& operator[](u32 n) const { return *(ptr() + n); }
};
extern "C" s32 func_0053C100(const Str* s, s32 a, u32 b);
extern "C" s32 func_0053BD90(const Str* s, u32 i) {
    if (!(i < s->len())) return -1;
    s8 c = (*s)[i];
    if (c > 5) return 1;
    if (c < 5) return -1;
    return func_0053C100(s, 0, i + 1) != -1;
}
