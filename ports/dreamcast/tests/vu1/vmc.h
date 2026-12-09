/* Real-mesh corpus reader + loader (tests/vu1/mesh_corpus.py output, docs/VU1.md "Mesh corpus").  TEST ONLY.
 * A corpus mesh is the exact VIF1 traffic the game sends for one Ninja mesh set: the library microcode (once), the
 * program microcode (when the program changes), the constants + BASE/OFFSET/MSCAL 0, and the mesh's prebuilt packet
 * from the .sno (UNPACK + MSCNT batches).  vmc_kick() pushes it through the game's own path:
 *   VMC_PATH_VIF  every VIF1 code to dc_vu1_vifcode() (src/platform/dc_vu1.c only), DIRECT to dc_gif_stream();
 *   VMC_PATH_DMA  a DMA REF chain kicked through dc_hw_w32(D1_TADR / D1_CHCR) (src/platform/dc_ps2hw.c walker:
 *                 needs dc_ps2hw.c linked; tag addresses are the buffers' low 28 bits, i.e. P0 RAM with the MMU off
 *                 or the dc_psmem mapping in the game).
 * The translated VU1 programs XGKICK their GIF packets to dc_gif_stream() (dc_ps2hw.c -> dc_gs_gif_stream, src/pvr).
 * The corpus blob must stay 16-byte aligned (VIF UNPACK / GIF qwords are read in place). */
#ifndef VMC_H
#define VMC_H
#include <stdint.h>

typedef struct { char magic[4]; uint32_t version, nmesh, nstream, off_mesh, off_stream, off_str, total; } vmc_hdr_t;
enum { VMC_LIB = 0, VMC_PROG = 1, VMC_CONST = 2, VMC_MESH = 3 };
typedef struct { uint32_t off, qwc, kind, key; } vmc_stream_t;
typedef struct {
    uint32_t name, model;                 /* string offsets: "<model>.sno#<mesh set>", model path under assets/.../unpacked */
    uint32_t s_lib, s_prog, s_const, s_mesh;   /* stream indices */
    uint32_t chunk;                       /* VU1 chunk key of the program (tools/vu1c.py vu1c_<key>) */
    uint32_t k;                           /* game program key (func_00522F20 / func_00523060, state 0) */
    uint32_t flags, nvert, nbatch;        /* vertex list flags; vertices / batches in the mesh packet */
    uint32_t tex, tex_index;              /* texture name (NSTL entry, .svr) string offset and NSTL index */
    uint32_t prmode;                      /* material PRMODE (0x18 = IIP|TME, 0x08 = IIP) */
    uint32_t mvp_word, prmode_word;       /* word offsets in the const stream: 16 floats world*view*proj (VU column
                                           * layout), PRMODE value (patch before vmc_kick to change camera / shading) */
} vmc_mesh_t;
typedef struct {
    const uint8_t *base; const vmc_hdr_t *h; const vmc_mesh_t *m; const vmc_stream_t *s; const char *str;
    uint32_t cur_prog;                    /* program stream last uploaded (0xFFFFFFFF none) */
    int lib_done;
} vmc_t;

enum { VMC_PATH_VIF = 0, VMC_PATH_DMA = 1 };

int vmc_open(vmc_t *v, const void *blob, uint32_t size);   /* 0 ok; resets the upload state */
static inline const char *vmc_str(const vmc_t *v, uint32_t o) { return v->str + o; }
static inline uint32_t *vmc_stream(const vmc_t *v, uint32_t si, uint32_t *nwords) {
    if (nwords) *nwords = v->s[si].qwc * 4;
    return (uint32_t *)(uintptr_t)(v->base + v->s[si].off);
}
/* Upload what the game would before drawing mesh i (library once, program if changed, constants), then the mesh.
 * Returns 0, or -1 for an unknown VIF code (VMC_PATH_VIF) / no DMA support. */
int vmc_kick(vmc_t *v, uint32_t i, int path);
extern void (*vmc_vu_hook)(void);                           /* tests: called after every MSCAL / MSCALF / MSCNT */
int vmc_feed_vif(const uint32_t *w, uint32_t nwords);       /* one VIF1 stream to dc_vu1_vifcode (VMC_PATH_VIF) */
#endif
