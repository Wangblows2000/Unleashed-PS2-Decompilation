/* EE COP1 sqrt.s returns sqrt(|x|) (no NaN on the EE); newlib sqrtf(-x) = NaN. Decomp units call sqrtf through
 * GCC's builtin (a call to _sqrtf at -Os), translated units already emit sqrtf(fabsf(x)) (mips2c). Linked with
 * -Wl,--wrap=sqrtf (Makefile GAME_WRAPS): every sqrtf reference gets the EE result. Original users: 0x003094B0
 * Standard_SqSqrtf (Squirrel sqrt(): script values), 0x00159B00, 0x00280E70, 0x00435F70, 0x004E8DF0, 0x00504100
 * (docs/ABI_AUDIT.md class 5). */
extern float __real_sqrtf(float);
float __wrap_sqrtf(float x) { return __real_sqrtf(__builtin_fabsf(x)); }
