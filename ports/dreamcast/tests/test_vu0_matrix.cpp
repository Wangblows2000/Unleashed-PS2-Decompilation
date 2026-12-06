/* Host regression test: original VU0 Matrix4_Multiply (0x005184C0) translated by tools/mips2c.py must equal a
 * reference 4x4 multiply. Run: make test_vu0. Buffers come from MAP_32BIT (translated code uses 32-bit addresses). */
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <sys/mman.h>
extern "C" { float dc_vu0_vf[32][4] __attribute__((aligned(16))) = {{0,0,0,1}}; float dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; uint32_t dc_vu0_vi[32];
const char *volatile dc_trace[32]; volatile uint32_t dc_trace_i;
void mips_bad_jump(const char*, uint32_t){} void mips_trap_insn(const char*, const char*){} uint32_t ps2_cop0_status(){return 0;} void ps2_cop0_set_status(uint32_t){} uint32_t ps2_cop0_count(){return 0;}
void ps2_di(){} void ps2_ei(){} uint32_t ps2_syscall(int32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t){return 0;} void *mips_resolve(uint32_t a){return (void*)(uintptr_t)a;}
uint32_t Matrix4_Multiply(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,float,float,float,float,float,float,float,float); }
int main() {
  float *A = (float*)mmap(0, 4096, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT, -1, 0), *B = A + 16, *C = A + 32; float R[16];
  for (int i = 0; i < 16; i++) { A[i] = (float)(i * 3 % 7) - 2.5f; B[i] = (float)(i * 5 % 11) * 0.5f - 1; }
  Matrix4_Multiply((uint32_t)(uintptr_t)C, (uint32_t)(uintptr_t)A, (uint32_t)(uintptr_t)B, 0,0,0,0,0, 0,0,0,0,0,0,0,0);
  /* VU0 row-vector convention: out row r = sum_k B[r][k] * A[k] */
  for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) { float s = 0; for (int k = 0; k < 4; k++) s += B[r*4+k] * A[k*4+c]; R[r*4+c] = s; }
  float e = 0; for (int i = 0; i < 16; i++) e = fmaxf(e, fabsf(C[i] - R[i]));
  printf("max err %g  C[0..3] %g %g %g %g\n", e, C[0], C[1], C[2], C[3]); return e > 1e-4;
}
