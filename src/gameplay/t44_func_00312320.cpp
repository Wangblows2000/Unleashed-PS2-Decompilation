#include "common.h"
struct Tag { Tag() {} };
struct It { char* p; It(char* q) : p(q) {} };
struct Str {
    u32 flags; int size; char* data;
    char* begin() { return (flags & 1) ? data : (char*)this + 1; }
};
extern "C" void BasicString_ReplaceRange(Str*, int, int, int, int, Tag);
extern "C" It func_00312320(Str* s, It first, It last) {
    int n = last.p - first.p;
    BasicString_ReplaceRange(s, first.p - s->begin(), n, 0, 0, Tag());
    return first;
}
