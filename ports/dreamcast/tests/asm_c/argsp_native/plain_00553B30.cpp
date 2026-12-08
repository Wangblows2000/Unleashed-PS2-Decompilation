/* Stand-in for a GCC-compiled decomp C/C++ callee of translated code (tests/asm_c/run_argsp_native.sh): takes its
 * arguments in the universal register slots and never names the caller-sp global, like every decomp unit
 * (tools/prof/argsp_readers.py). argsp_reader() must return False for this source: the store before it is skipped. */
typedef unsigned int u32;
extern "C" u32 func_00553B30(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
    u32 *o = (u32 *)(unsigned long)a0;
    o[0] = a1; o[1] = a2; o[2] = a3; o[3] = t1; o[4] = t2; o[5] = t3; o[11] = 0;
    (void)t0; return a0;
}
