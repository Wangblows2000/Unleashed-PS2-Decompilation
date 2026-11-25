// Family template: static initialiser for one global object D_@A2@ built by an out-of-line default constructor
// @A0@ and registered with __register_global_object(obj, dtor @A1@, @node) (node: compiler-local .bss, rule R7).
// SYMBOL: *
#include "common.h"
struct CO_@A0@_@A1@ {
    u8 unk[0x10];
    CO_@A0@_@A1@();
    ~CO_@A0@_@A1@();
};
CO_@A0@_@A1@ D_@A2@;
