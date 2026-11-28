/*
 * func_003EF1B0 -- SLUS_218.46, 436 bytes. State dispatch through a local table of 10 pointers to non-virtual
 * member functions copied from .rodata (PMF constants {0, -1, func} at 0x007631B8, 16-byte stride; entries 0
 * and 1 are the same function), indexed by the byte at +0x1E5, called through __ptmf_scall. Same shape as
 * family w15_pmf<N>_dispatch_u8. Class and state names UNKNOWN.
 */
#include "common.h"
struct W15Pmf3EF1B0 {
    void func_003EF6F0();
    void func_003EF830();
    void func_003EF8F0();
    void func_003EF970();
    void func_003EFA30();
    void func_003EFAF0();
    void func_003EFBB0();
    void func_003EFC70();
    void func_003EFD30();
};
extern "C" void func_003EF1B0(W15Pmf3EF1B0* self) {
    void (W15Pmf3EF1B0::*tbl[10])() = { &W15Pmf3EF1B0::func_003EF6F0, &W15Pmf3EF1B0::func_003EF6F0, &W15Pmf3EF1B0::func_003EF830, &W15Pmf3EF1B0::func_003EF8F0, &W15Pmf3EF1B0::func_003EF970, &W15Pmf3EF1B0::func_003EFA30, &W15Pmf3EF1B0::func_003EFAF0, &W15Pmf3EF1B0::func_003EFBB0, &W15Pmf3EF1B0::func_003EFC70, &W15Pmf3EF1B0::func_003EFD30 };
    (self->*tbl[*((u8*)self + 0x1E5)])();
}
