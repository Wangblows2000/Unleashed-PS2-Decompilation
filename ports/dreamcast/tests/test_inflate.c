/* Host test: dc_inflate vs zlib (python-generated raw deflate). usage: test_inflate FILE.z FILE.raw */
#include "dc_inflate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char *rd(const char *p, long *n) { FILE *f = fopen(p, "rb"); unsigned char *b; fseek(f, 0, 2); *n = ftell(f); fseek(f, 0, 0); b = malloc(*n + 1); if (fread(b, 1, *n, f) != (size_t)*n) exit(3); fclose(f); return b; }
int main(int c, char **v) {
    long zn, rn, r; unsigned char *z = rd(v[1], &zn), *raw = rd(v[2], &rn), *o = malloc(rn + 16);
    r = dc_inflate(o, rn + 16, z, zn);
    if (r != rn || memcmp(o, raw, rn)) { printf("FAIL %s got %ld want %ld\n", v[1], r, rn); return 1; }
    return 0;
}
