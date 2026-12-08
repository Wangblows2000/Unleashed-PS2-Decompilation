/* Included first by the host-harness copies of translated units (tests/asm_c/m2cdiff_gen.py): deterministic MIPS
 * stack frames and recording indirect-call resolution (tests/asm_c/m2cdiff.cpp). */
#pragma once
extern "C" unsigned char *h_fpush(unsigned n);
extern "C" void h_fpop(unsigned n);
struct HFrame {
    unsigned char *p; unsigned n;
    explicit HFrame(unsigned n_) : n(n_) { p = h_fpush(n_); }
    ~HFrame() { h_fpop(n); }
};
extern "C" void *h_resolve_I(unsigned addr);
extern "C" void *h_resolve_F(unsigned addr);
extern "C" void *h_resolve_w_I(unsigned addr, unsigned h1, unsigned h2, unsigned h3);
extern "C" void *h_resolve_w_F(unsigned addr, unsigned h1, unsigned h2, unsigned h3);
