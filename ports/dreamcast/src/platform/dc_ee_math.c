/* EE COP1 sqrt.s returns sqrt(|x|) (no NaN on the EE); newlib sqrtf(-x) = NaN. Decomp units call sqrtf through
 * GCC's builtin (a call to _sqrtf at -Os), translated units already emit sqrtf(fabsf(x)) (mips2c). Linked with
 * -Wl,--wrap=sqrtf (Makefile GAME_WRAPS): every sqrtf reference gets the EE result. Original users: 0x003094B0
 * Standard_SqSqrtf (Squirrel sqrt(): script values), 0x00159B00, 0x00280E70, 0x00435F70, 0x004E8DF0, 0x00504100
 * (docs/ABI_AUDIT.md class 5). FSQRT through SH4ZAM shz_sqrtf (inline asm: no errno libcall, so no recursion into the
 * wrap) instead of newlib's software __ieee754_sqrtf: bit-identical under the game's FPSCR RM=RZ, DN=1 for every normal
 * input (tests/audit/fpsem sqrt_eq); a denormal |x| gives 0 (DN=1), the EE result (docs/SH4ZAM_ADOPTION.md P10). */
#include <sh4zam/shz_scalar.h>
float __wrap_sqrtf(float x) { return shz_sqrtf(__builtin_fabsf(x)); }
