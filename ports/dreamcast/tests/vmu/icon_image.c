/* Host helper for tests/vmu/check_icon.py: saves the game's SYS and DAT0 directories (state machine 0x4F8020 order:
 * mkdir, data, vew.ico, icon.sys last) through the real src/vmu backend with the build-time icon arrays
 * (vmuicon_gen.c from assets/tools/vmuicon/vmuicon.py, linked in like the game build does) onto a formatted RAM VMU,
 * and writes the 128 KiB image (flycast vmu_save_A1.bin layout) for the VMS parser (tests/vmu/vmu_ls.py).
 * usage: icon_image OUT.bin */
#include "../../src/vmu/vmu_card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const uint16_t dc_vmu_icon_pal[16];
extern const uint8_t dc_vmu_icon_bmp[512];

static uint8_t m[256][512];
static int r_read(void *ctx, int b, uint8_t *buf) { (void)ctx; memcpy(buf, m[b], 512); return 0; }
static int r_write(void *ctx, int b, const uint8_t *buf) { (void)ctx; memcpy(m[b], buf, 512); return 0; }
static void bcd_now(uint8_t *t) { static const uint8_t x[8] = { 0x20, 0x26, 0x12, 0x08, 0x12, 0x00, 0x00, 0x00 }; memcpy(t, x, 8); }

static int put(mcc_t *c, const char *p, const uint8_t *d, uint32_t n) {
    int fd = mcc_open(c, 1, p, 0x202), rc;
    if (fd < 0) return fd;
    if (n && (rc = mcc_write(c, fd, d, n)) != (int)n) { mcc_close(c, 1, fd); return rc < 0 ? rc : -99; }
    return mcc_close(c, 1, fd);
}
static int save(mcc_t *c, const char *dir, const char *dataname, uint32_t datasz) {
    static uint8_t data[0x5490], ico[61888], isys[964];
    char path[64]; int rc;
    for (uint32_t i = 0; i < sizeof data; i++) data[i] = (uint8_t)(i * 7 + datasz);
    mcc_isys_template(dir, isys);   /* the icon.sys the game writes */
    sprintf(path, "/%s", dir);
    if ((rc = mcc_open(c, 1, path, 0x40))) return rc;
    if ((rc = mcc_chdir(c, 1, path, NULL))) return rc;
    if ((rc = put(c, dataname, data, datasz)) || (rc = put(c, "vew.ico", ico, sizeof ico)) ||
        (rc = put(c, "icon.sys", isys, sizeof isys))) return rc;
    return mcc_chdir(c, 1, "/", NULL);
}

int main(int argc, char **argv) {
    vfs_t v; mcc_t *c = calloc(1, sizeof *c); int type, fr, fm, rc; FILE *f;
    if (argc != 2 || !c) { fprintf(stderr, "usage: icon_image OUT.bin\n"); return 2; }
    memset(&v, 0, sizeof v); v.bread = r_read; v.bwrite = r_write;
    if (vfs_format(&v, 0)) { fprintf(stderr, "format failed\n"); return 1; }
    mcc_init(c, r_read, r_write, NULL);
    c->now_bcd = bcd_now;
    c->icon_pal = dc_vmu_icon_pal; c->icon_bmp = dc_vmu_icon_bmp;   /* as src/platform/dc_rpc_mc.c card_init */
    mcc_getinfo(c, 1, &type, &fr, &fm);
    if ((rc = save(c, "BASLUS-21846SYS", "BASLUS-21846SYS", 0x10)) || (rc = save(c, "BASLUS-21846DAT0", "BASLUS-21846DAT0", 0x5490))) {
        fprintf(stderr, "save -> %d\n", rc); return 1;
    }
    if (!(f = fopen(argv[1], "wb")) || fwrite(m, 1, sizeof m, f) != sizeof m || fclose(f)) { perror(argv[1]); return 1; }
    printf("icon_image: SYS + DAT0 saved, commits %lu, %d free blocks -> %s\n", (unsigned long)c->commits,
           vfs_free_blocks(&c->vfs), argv[1]);
    return 0;
}
