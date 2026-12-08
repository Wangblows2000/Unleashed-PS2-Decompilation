// Fused multiply-add fixture (docs/ABI_AUDIT.md section 17, tools/audit/patches/fp_contract_off.patch).
// The forms mips2c emits for madd.s (acc + a * b), VU0 vmadd (per lane), and separate mul.s / add.s; a decomp a*b+c.
// With gamelink's FLAGS GCC contracts each into an SH-4 FMAC (one rounding); the EE rounds the product first.
typedef float f32;
extern "C" f32 fx_madd(f32 acc, f32 a, f32 b) { return acc + a * b; }
extern "C" void fx_vmadd(f32 *d, const f32 *acc, const f32 *a, const f32 *b) { for (int l = 0; l < 4; l++) d[l] = acc[l] + a[l] * b[l]; }
extern "C" f32 fx_sep(f32 a, f32 b, f32 c) { f32 t = a * b; return t + c; }
struct V { f32 x, y, z; };
extern "C" f32 fx_dot_add(const V *p, const V *q, f32 w) { return p->x * q->x + p->y * q->y + p->z * q->z + w; }
