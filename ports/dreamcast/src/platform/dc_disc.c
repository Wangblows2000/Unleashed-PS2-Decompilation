#include "dc_disc.h"
#include <string.h>
#include <ctype.h>
#ifdef _arch_dreamcast
#include <dc/cdrom.h>

static uint32_t g_root_lba, g_root_size;
static uint8_t  g_sec[2048] __attribute__((aligned(32)));

static int rd(uint32_t lba, uint32_t n, void *buf) {
    /* cdrom_read_sectors takes FAD (LBA + 150). */
    return cdrom_read_sectors(buf, lba + 150, n) == 0 ? 0 : -1;
}

int dc_disc_init(void) {
    cd_toc_t toc;
    uint32_t lba = 45000;
    int i;
    cdrom_reinit();
    if (cdrom_read_toc(&toc, true) == 0) {
        for (i = TOC_TRACK(toc.last); i >= TOC_TRACK(toc.first); i--)
            if (TOC_CTRL(toc.entry[i - 1]) == 4) { lba = TOC_LBA(toc.entry[i - 1]) - 150; break; }
    }
    if (rd(lba + 16, 1, g_sec) || memcmp(g_sec, "\001CD001", 6)) return -1;
    g_root_lba  = g_sec[156 + 2] | g_sec[156 + 3] << 8 | g_sec[156 + 4] << 16 | (uint32_t)g_sec[156 + 5] << 24;
    g_root_size = g_sec[156 + 10] | g_sec[156 + 11] << 8 | g_sec[156 + 12] << 16 | (uint32_t)g_sec[156 + 13] << 24;
    return 0;
}

static int namecmp(const uint8_t *rec, const char *name, size_t len) {
    size_t n = rec[32], i;
    const uint8_t *s = rec + 33;
    for (i = 0; i < n && s[i] != ';'; i++) ;
    n = i;
    if (n && s[n - 1] == '.') n--;              /* "NAME." for extension-less files */
    if (n != len) return 1;
    for (i = 0; i < n; i++) if (toupper(s[i]) != toupper((unsigned char)name[i])) return 1;
    return 0;
}

int dc_disc_open(const char *path, dc_disc_file *out) {
    uint32_t lba = g_root_lba, size = g_root_size;
    while (*path == '/' || *path == '\\') path++;
    while (*path) {
        const char *e = path;
        uint32_t s, found = 0;
        while (*e && *e != '/' && *e != '\\') e++;
        for (s = 0; s < (size + 2047) / 2048 && !found; s++) {
            uint32_t p = 0;
            if (rd(lba + s, 1, g_sec)) return -1;
            while (p < 2048 && g_sec[p]) {
                if (!namecmp(g_sec + p, path, (size_t)(e - path))) {
                    lba  = g_sec[p + 2] | g_sec[p + 3] << 8 | g_sec[p + 4] << 16 | (uint32_t)g_sec[p + 5] << 24;
                    size = g_sec[p + 10] | g_sec[p + 11] << 8 | g_sec[p + 12] << 16 | (uint32_t)g_sec[p + 13] << 24;
                    found = 1; break;
                }
                p += g_sec[p];
            }
        }
        if (!found) return -1;
        path = e;
        while (*path == '/' || *path == '\\') path++;
    }
    out->lba = lba; out->size = size;
    return 0;
}

int dc_disc_read(const dc_disc_file *f, uint32_t sct, uint32_t nsct, void *buf) {
    /* PIO path needs 2-byte alignment; use the bounce sector otherwise. */
    if (((uintptr_t)buf & 1) == 0) return rd(f->lba + sct, nsct, buf);
    while (nsct--) {
        if (rd(f->lba + sct++, 1, g_sec)) return -1;
        memcpy(buf, g_sec, 2048); buf = (char *)buf + 2048;
    }
    return 0;
}
#endif
