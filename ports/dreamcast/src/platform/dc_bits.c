/* libgcc's __ctzsi2 (every __builtin_ctz: TA and VM bit maps, VU1 vertex runs, ~400 calls an update) in place of the
 * archive's: that one isolates the bit and looks its byte up in the 256-byte __clz_tab, 150 cycles a call by the cache
 * model because code and table are cold each time. Here two cache lines of code and no data. x = 0 is undefined, as for the builtin.
 * Integer only: callers include fault handlers. Host test: tests/mem/bits_host.c (th-bits). */
int __ctzsi2(unsigned x);
int __ctzsi2(unsigned x) {
    int n = 0;
    if (!(x & 0xFFFF)) { x >>= 16; n = 16; }
    if (!(x & 0xFF)) { x >>= 8; n += 8; }
    if (!(x & 0xF)) { x >>= 4; n += 4; }
    if (!(x & 3)) { x >>= 2; n += 2; }
    return n + !(x & 1);
}
