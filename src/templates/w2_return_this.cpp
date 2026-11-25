// Family template: a member function that returns `this` unchanged (e.g. MSL/boost accessors that return the
// object itself as its allocator or base, identity conversions). Byte-identical for every class; the owning
// classes are unknown, so a free function with the address-based name is used.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkAny {
    u8 unk0;
};
extern "C" UnkAny* func_@SELF@(UnkAny* self) {
    return self;
}
