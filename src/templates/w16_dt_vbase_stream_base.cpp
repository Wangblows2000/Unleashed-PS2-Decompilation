// Family template: MW C++ virtual destructor of C_@A1@ : virtual C_@A2@ : CD_@A3@ (the virtual-base class of
// w16_dt_vbase_sp_stream, out of line here): virtual-base pointer at +0, vptr +4, virtual base at +8 (destroyed
// only for the complete object). Layout verified by byte match; identities TENTATIVE (basic_ios-style base).
// SYMBOL: __dt__10C_@A1@Fv
#include "common.h"
void operator delete(void* p);
#ifndef DEF_CD_@A3@
#define DEF_CD_@A3@
struct CD_@A3@ {
    virtual ~CD_@A3@();
    u32 unk4;
    long unk8[8];
};
#endif
#ifndef DEF_C_@A2@
#define DEF_C_@A2@
struct C_@A2@ : CD_@A3@ {
    virtual ~C_@A2@() {}
};
#endif
struct C_@A1@ : virtual C_@A2@ {
    virtual ~C_@A1@();
};
C_@A1@::~C_@A1@() {}
