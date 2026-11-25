// Family template: static initialiser (compiler-generated __sinit) for one global object whose constructor takes
// two empty argument objects by const reference (e.g. comparator/allocator tags). The object D_@A2@ is built by
// CO ctor @A0@ and registered with __register_global_object(obj, dtor @A1@, @node) - the 12-byte destructor-chain
// node is compiler-local .bss (verified by rule R7 against the zero-filled original).
// SYMBOL: *
#include "common.h"
struct UnkArgA { UnkArgA() {} };
struct UnkArgB { UnkArgB() {} };
struct CO_@A0@_@A1@ {
    u8 unk[0x10];
    CO_@A0@_@A1@(const UnkArgA& a, const UnkArgB& b);
    ~CO_@A0@_@A1@();
};
CO_@A0@_@A1@ D_@A2@ = CO_@A0@_@A1@(UnkArgA(), UnkArgB());
