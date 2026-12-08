/* Cold-code test functions (tests/mem/coldtest.c): each in its own 64 KiB page of .cold (coldsplit.py places them,
 * dc_cold.c pages them from COLD.BIN on the test disc). Literal-pool constants make every call also a data read
 * from the paged page; cf_chain recurses across all pages (deeper than the frame pool: returns re-fault). */
#define COLD __attribute__((noipa, aligned(65536)))
int cf_hot(int x);
#define F(n) COLD int cf_##n(int x) { volatile unsigned k = 0x13570000u + n; return (int)(x * (n + 3) + (int)(k & 0xFFFF)) ^ (int)0x2468ACE0; }
F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9) F(10)
int (*const cf_tab[11])(int) = { cf_0, cf_1, cf_2, cf_3, cf_4, cf_5, cf_6, cf_7, cf_8, cf_9, cf_10 };
/* chain: cf_chain(d) runs on its own page, calls cf_tab[d] (another page) and recurses; also calls the resident cf_hot */
COLD int cf_chain(int d, int x) {
    if (d < 0) return cf_hot(x);
    int a = cf_tab[d](x);
    return a + cf_chain(d - 1, x + 1);
}
