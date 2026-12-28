/* Host test of the packed overlay pages: tests/mem/ovlpage_host.sh.  TEST ONLY.
 * argv: IMAGE.SH4 PLAIN: every page of the image through the reader's own code (pg_sct .. dc_overlay_page_ok of dc_overlay.c, dc_lzp_decode)
 * must be the plain image's bytes and zeros behind them, straight from "the disc" and again from the sectors dc_lzp_got was handed (what the
 * packed store keeps); a frame's neighbours stay as they are; a page with a damaged byte is refused, or its bytes are right all the same. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define DC_LZP_HOST 1
#include "../src/mem/dc_lzp.c"
#define DC_VM_FRAME 65536u
typedef struct { uint32_t lba, size; } dc_disc_file;
typedef struct { uint32_t lba, nsct; void *buf; int opt; } dc_disc_req;
#define DC_DISC_AHEAD (-1)
#include "ovlhdr_body.inc"
static struct { dc_ovl_hdr h; dc_disc_file f; volatile int on; } res[2];
static dc_disc_req last;
static int dc_disc_submit(dc_disc_req *q, int front) { (void)front; last = *q; return 0; }
static uint8_t kept[DC_VM_FRAME]; static uint32_t kept_n, kept_key;
static void got(uint32_t key, const uint8_t *d, uint32_t n) { memcpy(kept, d, n); kept_n = n; kept_key = key; }
static void (*dc_lzp_got)(uint32_t, const uint8_t *, uint32_t) = got;
#include "ovlpage_body.inc"
static uint8_t *load(const char *p, uint32_t *n) {
    FILE *f = fopen(p, "rb"); if (!f) { perror(p); exit(2); }
    fseek(f, 0, SEEK_END); *n = (uint32_t)ftell(f); rewind(f);
    uint8_t *b = calloc(1, *n + 4096); if (fread(b, 1, *n, f) != *n) exit(2);
    fclose(f); return b;
}
static uint8_t mem[3 * DC_VM_FRAME] __attribute__((aligned(32)));
int main(int c, char **v) {
    uint32_t n, m, bad = 0, caught = 0, same = 0, sct = 0, packed = 0;
    if (c < 3) return 2;
    uint8_t *img = load(v[1], &n), *plain = load(v[2], &m), *fr = mem + DC_VM_FRAME;
    memcpy(&res[0].h, img, sizeof res[0].h); res[0].f.size = n; res[0].f.lba = 0; res[0].on = 1;
    const dc_ovl_hdr *h = &res[0].h;
    if (h->magic != DC_OVL_MAGIC || h->code != m) { printf("ovlpage_host: %s: header\n", v[1]); return 1; }
    for (uint32_t p = 0; p < h->npages; p++) {
        const uint32_t key = DC_OVL_L2KEY + (h->va - DC_OVL_VA) / DC_VM_FRAME + p, len = m - p * DC_VM_FRAME < DC_VM_FRAME ? m - p * DC_VM_FRAME : DC_VM_FRAME;
        static uint8_t want[DC_VM_FRAME];
        memset(want, 0, sizeof want); memcpy(want, plain + p * DC_VM_FRAME, len);
        for (int d = 0; d < 41; d++) {                   /* 0: as it is; then with one byte changed */
            dc_disc_req q;
            memset(mem, 0xA5, sizeof mem); kept_n = 0;
            if (dc_overlay_page_submit(key, fr, &q) || q.lba * 2048u + q.nsct * 2048u > n || (uint8_t *)q.buf < fr || (uint8_t *)q.buf + q.nsct * 2048 > fr + DC_VM_FRAME) { printf("page %u: request\n", p); bad++; break; }
            memcpy(q.buf, img + q.lba * 2048u, q.nsct * 2048u);
            if (d) ((uint8_t *)q.buf)[(uint32_t)rand() % (q.nsct * 2048u)] ^= (uint8_t)(1u << rand() % 8);
            const int ok = dc_overlay_page_ok(key, fr), right = !memcmp(fr, want, DC_VM_FRAME);
            if (ok && !right) { printf("page %u: wrong bytes taken (%d)\n", p, d); bad++; }
            if (!d && !ok) { printf("page %u: refused\n", p); bad++; }
            if (d) { caught += !ok; same += ok && right; }
            for (uint32_t i = 0; i < DC_VM_FRAME; i++) if (mem[i] != 0xA5 || mem[2 * DC_VM_FRAME + i] != 0xA5) { printf("page %u: a neighbour frame was written\n", p); bad++; break; }
            if (d) continue;
            sct += q.nsct;
            if (dc_overlay_packed(key) != (kept_n / 2048)) { printf("page %u: %u sectors kept, %u said\n", p, kept_n / 2048, dc_overlay_packed(key)); bad++; }
            if (!kept_n) continue;
            packed++;
            memset(fr, 0x5A, DC_VM_FRAME); memcpy(fr + DC_VM_FRAME - kept_n, kept, kept_n);   /* dc_coldpk.h pk_get */
            if (kept_key != key || dc_overlay_unpack(key, fr) || memcmp(fr, want, DC_VM_FRAME)) { printf("page %u: wrong from its packed copy\n", p); bad++; }
        }
    }
    uint32_t x; if (key_hdr(DC_OVL_L2KEY + (h->va - DC_OVL_VA) / DC_VM_FRAME + h->npages, &x) || dc_overlay_packed(DC_OVL_L2KEY + (h->va - DC_OVL_VA) / DC_VM_FRAME - 1)) { printf("a page outside the window\n"); bad++; }
    res[0].on = 0; if (!dc_overlay_unpack(DC_OVL_L2KEY + (h->va - DC_OVL_VA) / DC_VM_FRAME, fr)) { printf("a page of an overlay that is gone\n"); bad++; }
    printf("ovlpage_host: %-12s %2u pages (%u packed), %u sectors instead of %u, damaged: %u refused, %u harmless: %s\n", h->name, h->npages, packed, sct, (m + 2047) / 2048, caught, same, bad ? "FAIL" : "same bytes");
    free(img); free(plain);
    return bad != 0;
}
