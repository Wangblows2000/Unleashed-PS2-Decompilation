/* AICA SE path test: real SE banks through the original SNDFI.IRX driver (AOT, src/aica/) on the AICA.
 * Replays the EE client sequence of the game (func_006969C0 / 00696BB8 / 00504F10 / 006972D8 / 00698AC0 /
 * 00699980 / 0069A2E0 / 00699DA8 / 00699F20): SNDF init, bank size table, IOP part via SetDma, SPU part via
 * IOP-heap staging + rSdVoiceTrans, bank activate, then SFSV request packets per frame.
 * Serial lines "AICA-TEST:" carry timestamps (ms since boot) to correlate with flycast's audio.wav. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "aica/aica_sd.h"
#include "aica/iop_env.h"
#include "aica/vag_adpcm.h"
#include <dc/g2bus.h>
#include <math.h>

int dc_sndf_rpc(uint32_t sid, uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize);
int dc_sdr_rpc(uint32_t fno, void *send, uint32_t ssize, void *recv, uint32_t rsize);
int dc_sndf_setdma(uint32_t src, uint32_t dst, uint32_t size);

#define BANK(n) extern const uint8_t n[], n##_end[];
BANK(bank_obj_cmn) BANK(bank_obj_cmn_sonic) BANK(bank_system_menu)
static const struct { const uint8_t *p, *e; const char *name; uint16_t id; uint8_t nse; } banks[] = {
    { bank_obj_cmn, bank_obj_cmn_end, "se_obj_cmn", 0x07ae, 11 },
    { bank_obj_cmn_sonic, bank_obj_cmn_sonic_end, "se_obj_cmn_sonic", 0x08ae, 24 },
    { bank_system_menu, bank_system_menu_end, "se_system_menu", 0, 0 },
};
#define NB (sizeof banks / sizeof banks[0])
#define SNDF 0x534E4446u
#define SFSV 0x53465356u

static uint32_t rpcbuf[0x400] __attribute__((aligned(64)));
static uint8_t mirror[0x3080] __attribute__((aligned(64)));
static uint8_t pkt[0xA40] __attribute__((aligned(64)));
static uint8_t reply[0x1C0] __attribute__((aligned(64)));
static int npkt;
static int max_se = 10, se_frames = 42;

static uint64_t ms(void) { return timer_ms_gettime64(); }
static uint32_t sndf(uint32_t fno, const uint32_t *a, int n, uint32_t rsize) {
    memset(rpcbuf, 0, 0x40);
    if (n) memcpy(rpcbuf, a, (size_t)n * 4);
    dc_sndf_rpc(SNDF, fno, rpcbuf, (uint32_t)n * 4, rpcbuf, rsize);
    return rpcbuf[0];
}
static void q(uint16_t cmd, uint16_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) {   /* func_00697E48 */
    uint8_t *e = pkt + 20 * npkt;
    memcpy(e, &cmd, 2); memcpy(e + 2, &a1, 2); memcpy(e + 4, &a2, 4); memcpy(e + 8, &a3, 4); memcpy(e + 12, &t0, 4); memcpy(e + 16, &t1, 4);
    npkt++;
}
static void flush(void) {                                                                         /* func_00698D90 */
    if (!npkt) return;
    pkt[0xA00] = (uint8_t)npkt; pkt[0xA01] = (uint8_t)npkt;
    dc_sndf_rpc(SFSV, 0, pkt, 0xA40, reply, 0x1C0);
    npkt = 0;
    memset(pkt, 0, sizeof pkt);
}
static uint32_t sdr(uint32_t cmd, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5) {   /* sceSdRemote */
    uint32_t s[16] = { 0, p1, p2, p3, p4, p5 }, r[4] = { 0 };
    dc_sdr_rpc(cmd, s, 0x40, r, 0x10);
    return r[0];
}
/* Read back the converted SPU part of a bank from AICA RAM and compare it with the original VAG decode:
 * exact byte match against a fresh encode, and SNR of the AICA decode vs the SPU2 decode. */
static void verify_bank(const uint8_t *d, uint32_t spu) {
    const uint32_t *h = (const uint32_t *)d;
    const uint8_t *v = d + h[7];
    uint32_t nb = h[6] >> 4, bad = 0;
    vag_dec_t vd = { 0, 0 }; aadpcm_t enc, dec; aadpcm_reset(&enc); aadpcm_reset(&dec);
    int16_t pcm[28], out[28]; uint8_t mine[14], ram[14];
    double es = 0, en = 0; int start = 1;
    for (uint32_t b = 0; b < nb; b++) {
        if (start) { vd.h1 = vd.h2 = 0; aadpcm_reset(&enc); aadpcm_reset(&dec); start = 0; }
        int pre = (v[b * 16] & 0xF0) == AICA_BLK_MARK;   /* build-time converted bank: compare the stored bytes */
        if (pre) memcpy(mine, v + b * 16 + 2, 14);
        else { vag_decode_block(v + b * 16, pcm, &vd); aadpcm_encode(pcm, 28, mine, &enc); }
        uint32_t a = aica_sd_map(spu + b * 16);
        for (int i = 0; i < 14; i += 2) { uint16_t w = g2_read_16(0xA0800000u + a + i); ram[i] = w & 0xFF; ram[i + 1] = w >> 8; }
        if (memcmp(mine, ram, 14)) bad++;
        aadpcm_decode(ram, 28, out, &dec);
        if (!pre) for (int i = 0; i < 28; i++) { double e = pcm[i] - out[i]; es += (double)pcm[i] * pcm[i]; en += e * e; }
        if (v[b * 16 + 1] & 1) start = 1;
    }
    printf("AICA-TEST: verify spu=%#lx blocks=%lu mismatched=%lu snr_db=%.2f\n", (unsigned long)spu, (unsigned long)nb,
           (unsigned long)bad, es > 0 ? 10.0 * log10(es / (en > 0 ? en : 1)) : 0.0);
}
static void frames(int n) { while (n-- > 0) { flush(); thd_sleep(16); } }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    printf("AICA-TEST: start t=%llu\n", (unsigned long long)ms());
    uint32_t a1300[6] = { 0x32000, 0, 0, 1, 0, 0 };
    sndf(0x1300, a1300, 6, 4);
    uint32_t a100[2] = { 48000, 0 };   /* word 1 = pitch offset (IOP f_059f4 subtracts it); EE: 1200*log2(48000/48000) = 0 */
    uint32_t r0 = sndf(0x100, a100, 2, 8), iop_base = rpcbuf[1];
    uint32_t a1600[1] = { (uint32_t)(uintptr_t)mirror };
    sndf(0x1600, a1600, 1, 4);
    printf("AICA-TEST: init r=%ld iop_base=%#lx t=%llu\n", (long)r0, (unsigned long)iop_base, (unsigned long long)ms());

    uint32_t sizes[0x60] = { 0 };
    for (unsigned b = 0; b < NB; b++) {
        const uint32_t *h = (const uint32_t *)banks[b].p;
        sizes[b] = (h[4] + 31) & ~31u; sizes[0x30 + b] = (h[6] + 63) & ~63u;
        q(1, (uint16_t)b, 0, 0, 0xA0001100u, 0);                                  /* func_00699458(b, 0xA0001100, 0) */
        sndf(0x700 | b, NULL, 0, 4);
    }
    frames(1);
    printf("AICA-TEST: sizes r=%ld\n", (long)sndf(0x300, sizes, 0x60, 4));

    uint32_t iop_off = 0, spu_off = 0;
    const uint32_t stage = 0x00100000u, chunk = 0x8000;      /* sceSifAllocIopHeap address range of dc_rpc_iop.c */
    for (unsigned b = 0; b < NB; b++) {
        const uint8_t *d = banks[b].p;
        const uint32_t *h = (const uint32_t *)d;
        uint64_t t0 = timer_us_gettime64();
        uint32_t tb0 = aica_sd_stats.trans_us;
        dc_sndf_setdma((uint32_t)(uintptr_t)d, iop_base + iop_off, h[4]);
        uint32_t spu = 0x20000 + spu_off;
        for (uint32_t o = 0; o < h[6]; o += chunk) {
            uint32_t n = h[6] - o < chunk ? h[6] - o : chunk;
            dc_sndf_setdma((uint32_t)(uintptr_t)(d + h[7] + o), stage, n);
            uint32_t r = sdr(0x80D0, 1, 0, stage, spu + o, n);
            if (r != n && r != 0) printf("AICA-TEST: VoiceTrans r=%#lx n=%#lx\n", (unsigned long)r, (unsigned long)n);
            sdr(0x80F0, 1, 0, 0, 0, 0);
        }
        uint32_t ra = sndf(0xA00 | b, NULL, 0, 4);
        printf("AICA-TEST: bank %u %s iop=%#lx spu=%#lx+%#lx activate=%ld load_us=%llu conv_us=%lu\n", b, banks[b].name,
               (unsigned long)(iop_base + iop_off), (unsigned long)spu, (unsigned long)h[6], (long)ra,
               (unsigned long long)(timer_us_gettime64() - t0), (unsigned long)(aica_sd_stats.trans_us - tb0));
        verify_bank(d, spu);
        iop_off += sizes[b]; spu_off += sizes[0x30 + b];
    }
    printf("AICA-TEST: waves=%lu long_waves=%lu trans_bytes=%lu trans_us=%lu preconv_blocks=%lu miss_blocks=%lu dma_bytes=%lu sq_bytes=%lu\n", (unsigned long)aica_sd_stats.waves,
           (unsigned long)aica_sd_stats.long_waves, (unsigned long)aica_sd_stats.trans_bytes, (unsigned long)aica_sd_stats.trans_us,
           (unsigned long)aica_sd_stats.preconv, (unsigned long)aica_sd_stats.miss_blocks, (unsigned long)aica_sd_stats.dma_bytes, (unsigned long)aica_sd_stats.sq_bytes);
    frames(10);

    aica_sd_trace = 1;
    uint64_t busy0 = iop_busy_time_us(), w0 = timer_us_gettime64();
    int slot = 0;
    for (unsigned b = 0; b < NB; b++) {
        int nse = banks[b].nse > max_se ? max_se : banks[b].nse;
        for (int k = 0; k < nse; k++) {
            uint32_t se = ((uint32_t)k << 16) | banks[b].id;
            uint32_t kon = aica_sd_stats.keyon;
            q(3, 0xFFFF, 0xF00, (uint32_t)slot, se, 0);                           /* func_00699980(se, 0) */
            q(3, 0xFFFF, 0x1200, (uint32_t)slot, 0x2D, 0x40);
            q(3, 0xFFFF, 0x1C00, (uint32_t)slot, 127, 0);                         /* func_0069A2E0 */
            q(3, 0xFFFF, 0x1000, (uint32_t)slot, 0, 0);                           /* func_00699DA8 */
            uint64_t ts = ms();
            frames(se_frames);
            printf("AICA-TEST: se %#08lx slot %d t=%llu keyon+%lu\n", (unsigned long)se, slot, (unsigned long long)ts,
                   (unsigned long)(aica_sd_stats.keyon - kon));
            q(3, 0xFFFF, 0x1100, (uint32_t)slot, 0, 0);                           /* func_00699F20(slot+1) queues slot */
            frames(6);
            slot = (slot + 1) % 0x30;
        }
    }
    uint64_t busy = iop_busy_time_us() - busy0, wall = timer_us_gettime64() - w0;
    printf("AICA-TEST: iop_busy_us=%llu wall_us=%llu sh4_pct_x100=%llu timer_ticks=%lu keyon=%lu keyoff=%lu envx=%lu g2w=%lu\n",
           (unsigned long long)busy, (unsigned long long)wall, (unsigned long long)(busy * 10000 / (wall ? wall : 1)),
           (unsigned long)iop_timer_ticks(), (unsigned long)aica_sd_stats.keyon, (unsigned long)aica_sd_stats.keyoff,
           (unsigned long)aica_sd_stats.envx_reads, (unsigned long)aica_sd_stats.aica_writes);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
