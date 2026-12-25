/* Square root of |x| as the EE's sqrt.s: FSQRT in place (at -Os GCC calls _sqrtf, i.e. __wrap_sqrtf in dc_ee_math.c: the same value). */
#pragma once
static inline __attribute__((always_inline)) float ee_root(float x) {
    x = __builtin_fabsf(x);
#ifdef __sh__
    __asm__("fsqrt %0" : "+f"(x));
    return x;
#else
    return __builtin_sqrtf(x);
#endif
}
