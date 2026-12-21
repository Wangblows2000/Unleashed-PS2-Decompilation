typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern "C" { void g(void*); void h(int);
extern s32 D_0076062C[]; extern s32 D_00760630[];
/* 1 distinct extern decls that overlap in the original image */
int alias1() { D_00760630[0] = 1; D_0076062C[1] = 2; return D_00760630[0] + 91000; }
int alias2(int i) { D_00760630[0] = 1; D_0076062C[i] = 2; return D_00760630[0] + 92000; }
int cmp1() { return (D_0076062C + 1 == D_00760630) ? 93001 : 93002; }
/* 2 bool from a foreign byte */
struct S { bool b; u8 c; };
int bool1(S* s) { return (!s->b) + 94000; }
int bool2(S* s, S* t) { return (s->b == t->b) ? 95001 : 95002; }
int bool3(S* s) { return s->b ? 96001 : 96002; }
int bool4(S* s) { int n = 0; n += s->b; return n + 97000; }
/* 3 null test on the address of a first member / of an offset member */
struct N { int first; int second; };
void addr1(N* p) { if (&p->first) g(p); }
void addr2(N* p) { if (&p->second) g(p); }
/* 4 pointer wrap */
int pw(char* p, u32 n) { return (p + n < p) ? 98001 : 98002; }
/* 5 uninitialised local used in a condition */
int un1(int a) { int x; if (a) x = 5; return x + 99000; }
/* 6 out-of-bounds read of a declared-size array (decomp pads) */
struct P { u8 pad[4]; }; extern P D_00800000;
int oob(int i) { int s = 0; for (int k = 0; k < i; k++) s += D_00800000.pad[k]; return s; }
int oob2() { return D_00800000.pad[6] + 88000; }
/* 7 shift count >= 32 */
u32 sh1(u32 x, u32 n) { return x << n; }
/* 8 signed char default / enum */
enum E { A, B, C }; int en(E e) { switch (e) { case A: return 1; case B: return 2; case C: return 3; } return 81000; }
/* 9 division */
int dv(int a, int b) { return a / b; }
/* 10 extern const: values read through const-declared symbols that the game writes */
extern const s32 D_00700000; int cst() { h(1); int a = D_00700000; h(2); return a + D_00700000; }
/* 11 memcpy with overlapping regions / null with n=0: skip */
/* 12 float to int out of range */
int fi(float f) { return (int)f; }
unsigned fu(float f) { return (unsigned)f; }
}
