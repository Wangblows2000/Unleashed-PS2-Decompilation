/* Native libcdvd servers on GD-ROM. The unchanged EE libcdvd (0x66FE70-0x671500) binds 0x592 (init), 0x593
 * (S-cmd), 0x595 (N-cmd), 0x597 (search file), 0x59A/0x59C (disc ready). fnos from the binary:
 *   0x597 fno0 SearchFile: send+0x24 path[256]; server fills sceCdlFILE at send+0 {lsn,size,name[16],date[8]}
 *   0x595 N-cmd: 1 Read {lsn,sectors,buf,try,spin,pattern}, 5 Seek, 0xE Break
 *   0x593 S-cmd: 1 ReadClock (recv[0]=ok, recv+4: stat,sec,min,hour,pad,day,month,year BCD), 4 Status,
 *                0xC DiskType, 0x16 Pause/Stop; 0x59A/0x59C DiskReady -> 2 (SCECdComplete).
 * LSN space: SearchFile returns the file's ABSOLUTE GD-ROM LBA as lsn (the PS2 disc LSNs are not used on DC); Read
 * treats lsn as absolute LBA, so path->lsn->read stays self-consistent for the original CRI sceCd users.
 * Read completes synchronously (end function is run by dc_sifrpc); head/tail scratch (send+0x10/0x14) stays zero. */
#include "dc_sifrpc.h"
#include "dc_disc.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

static void wr32(void *s, int o, uint32_t v) { *(uint32_t *)((char *)s + o) = v; }
static uint32_t rd32(const void *s, int o) { return *(const uint32_t *)((const char *)s + o); }
static uint8_t bcd(int v) { return (uint8_t)((v / 10) << 4 | v % 10); }

static void search(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    char path[260]; const char *p = (const char *)send + 0x24; char *s; dc_disc_file f; int ok = 0;
    (void)fno; (void)ssize; (void)rsize;
    strncpy(path, p, 255); path[255] = 0;
    if ((s = strchr(path, ':'))) memmove(path, s + 1, strlen(s));        /* "cdrom0:" */
    if ((s = strrchr(path, ';'))) *s = 0;                                  /* ";1" version */
    if (dc_disc_open(path, &f) == 0) ok = 1;
    else {   /* PS2ROOT layout differs on the DC disc: retry by file name at the root */
        const char *b = path, *q;
        for (q = path; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
        if (dc_disc_open(b, &f) == 0) ok = 1;
    }
    if (ok) {
        const char *b = path, *q; uint8_t *o = send; int i;
        for (q = path; *q; q++) if (*q == '\\' || *q == '/') b = q + 1;
        memset(o, 0, 0x24);
        wr32(o, 0, f.lba); wr32(o, 4, f.size);
        for (i = 0; i < 15 && b[i]; i++) o[8 + i] = (uint8_t)toupper((unsigned char)b[i]);
    } else printf("CDVD: SearchFile miss '%s'\n", p);
    wr32(recv, 0, (uint32_t)ok);
}

static void ncmd(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    (void)ssize; (void)rsize;
    if (fno == 1) {   /* Read: lsn = absolute LBA, 2048 B sectors */
        static const dc_disc_file raw = { 0, 0xFFFFFFFFu };
        uint32_t lsn = rd32(send, 0), n = rd32(send, 4);
        void *buf = (void *)(uintptr_t)rd32(send, 8);
        if (dc_disc_read(&raw, lsn, n, buf)) printf("CDVD: read lsn %u x%u failed\n", (unsigned)lsn, (unsigned)n);
        return;   /* async call: no recv */
    }
    if (fno == 5 || fno == 0xE) { if (recv) wr32(recv, 0, 1); return; }   /* Seek / Break */
    printf("CDVD: ncmd fno %u unhandled\n", (unsigned)fno);
    if (recv) wr32(recv, 0, 1);
}

static void scmd(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    (void)send; (void)ssize;
    if (fno == 1 && rsize >= 16) {   /* ReadClock from the RTC (BCD) */
        time_t t = time(0); struct tm *tm = gmtime(&t); uint8_t *r = recv;
        wr32(recv, 0, 1);
        r[4] = 0; r[5] = bcd(tm->tm_sec); r[6] = bcd(tm->tm_min); r[7] = bcd(tm->tm_hour);
        r[8] = 0; r[9] = bcd(tm->tm_mday); r[10] = bcd(tm->tm_mon + 1); r[11] = bcd(tm->tm_year % 100);
        return;
    }
    if (fno == 4) { wr32(recv, 0, 0x0A); return; }    /* Status: spinning, paused (idle) */
    if (fno == 0xC) { wr32(recv, 0, 0x14); return; }  /* DiskType: PS2 DVD */
    wr32(recv, 0, 1);                                  /* 0x16 Pause etc: success */
}

static void ready(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    (void)fno; (void)send; (void)ssize; (void)rsize;
    wr32(recv, 0, 2);   /* SCECdComplete */
}
static void init(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize) {
    (void)fno; (void)send; (void)ssize;
    if (rsize >= 4) memset(recv, 0, rsize > 16 ? 16 : rsize);
}

void dc_rpc_cdvd_init(void) {
    dc_sifrpc_register(0x80000592u, init, "cdvd-init");
    dc_sifrpc_register(0x80000593u, scmd, "cdvd-scmd");
    dc_sifrpc_register(0x80000595u, ncmd, "cdvd-ncmd");
    dc_sifrpc_register(0x80000597u, search, "cdvd-search");
    dc_sifrpc_register(0x8000059Au, ready, "cdvd-ready");
    dc_sifrpc_register(0x8000059Cu, ready, "cdvd-ready2");
}
