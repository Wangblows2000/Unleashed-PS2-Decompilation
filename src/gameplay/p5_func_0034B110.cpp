#include "common.h"
struct Elem_0034B110 {
    char pad[0x30];
};
struct Buf_0034B110 {
    Elem_0034B110* p;
};
struct Tag_0034B110 {
};
struct DerivedTag_0034B110 : Tag_0034B110 {
    DerivedTag_0034B110() {}
};
extern "C" void func_00349540(void* self, Elem_0034B110* first, Elem_0034B110* last, Tag_0034B110 tag);
struct Vec_0034B110 {
    s32 cap;
    s32 size;
    Buf_0034B110 buf;
    const Buf_0034B110* getBuf() const { return &buf; }
    Elem_0034B110* begin() const { return getBuf()->p; }
    Elem_0034B110* end() const { return getBuf()->p + size; }
};
extern "C" Vec_0034B110* func_0034B110(Vec_0034B110* self, Vec_0034B110* other) {
    if (self != other) {
        func_00349540(self, other->begin(), other->end(), DerivedTag_0034B110());
    }
    return self;
}
