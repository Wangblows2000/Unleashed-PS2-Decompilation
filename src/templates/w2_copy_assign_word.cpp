// Family template: copy assignment of a one-word object returning *this (`T& T::operator=(const T& o)` with a
// single pointer/integer member, e.g. an iterator or raw-pointer wrapper). No relocations; the owning classes are
// unknown, so a free function with the address-based name is used.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkWord {
    u32 unk0;
};
extern "C" UnkWord* func_@SELF@(UnkWord* self, const UnkWord& o) {
    self->unk0 = o.unk0;
    return self;
}
