/* Stand-in for a native callee that reads EE stack args through the caller-sp global, the way src/platform/dc_sifrpc.c
 * reads arg 9 of sceSifCallRpc (tests/asm_c/run_argsp_native.sh). argsp_reader() must return True for this source, so
 * the caller keeps `dc_mips_argsp = sp` even when the binary's row says the address reads no stack args. */
typedef unsigned int u32;
extern "C" volatile u32 dc_mips_argsp;
extern "C" u32 func_00553B30(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
    u32 *o = (u32 *)(unsigned long)a0, *sp = (u32 *)(unsigned long)dc_mips_argsp;
    o[0] = a1; o[1] = a2; o[2] = a3; o[3] = t1; o[4] = t2; o[5] = t3; o[11] = 0;
    o[6] = sp[0]; o[7] = sp[2];   /* args 9, 10: incoming +0, +8 */
    (void)t0; return a0;
}
