/* Host execution of a translated call closure (tests/asm_c/closure_host.py): the units' MIPS stack frames come from
 * a bump stack in the low 32-bit space (their addresses are stored as u32), everything else runs as translated. */
#pragma once
extern "C" unsigned char *ch_fpush(unsigned n);
extern "C" void ch_fpop(unsigned n);
struct HFrame {
    unsigned char *p; unsigned n;
    explicit HFrame(unsigned n_) : n((n_ + 15) & ~15u) { p = ch_fpush(n); }
    ~HFrame() { ch_fpop(n); }
};
