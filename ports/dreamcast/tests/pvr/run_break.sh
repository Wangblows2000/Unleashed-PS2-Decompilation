#!/bin/bash
# tests/pvr/run_break.sh DIR : src/ in DIR with 24 parts of an ordinary strip run's calls (gs_pvr.c gs_pvr_vu_run, run_open, vu_close) that pvrtest_run.c breaks one after the other (brk).
#   RUNFL=-DRUN_BREAK=24 for this and the old sources: run_eq.sh build bold OLD ...; build bnew DIR ...; WALL=900 TMO=900 FIELDS=30000 run each; run_eq.sh brk bold bnew
set -e
cd "$(dirname "$0")/../.."
D=$1; rm -rf $D; mkdir -p $D; cp -r src $D/; n=$D/src/pvr/gs_pvr.c
g() { local c=$(md5sum < $n); sed -i "$2" $n; [ "$c" != "$(md5sum < $n)" ] || { echo "run_break: $1: nothing to break"; exit 1; }; }
R='/^__attribute__((noinline)) void gs_pvr_vu_run_open/,/^}/'; Q='/^__attribute__((noinline)) int gs_pvr_vu_run(/,/^}/'; C='/^__attribute__((noinline)) static void vu_close/,/^}/'
A='/^static __attribute__((noinline)) void run_rare/,/^}/'; T='/^static inline void vu_take(/,/^}/'; G='/^static __attribute__((noinline)) void vu_regs/,/^}/'
g less "$R s/ta_less\[l\] += TA_ENTRY_VRAM;/if (brk != 1) &/"
g clip "$R s/if (\(cur.clip_en ? .*cm\[l\] ^ 1\)) {/if (brk != 2 \&\& (\1)) {/"
g cull "$R s/ | cu;/ | (brk == 3 ? 0 : cu);/"
g cullser "$R s/lserial\[l\] = r->cull != PVR_CULLING_SMALL ?/lserial[l] = r->cull != PVR_CULLING_SMALL \&\& brk != 4 ?/"
g table "$R s/s->at = at; else/s->at = brk == 5 ? NULL : at; else/"
g lowest "$R s/s->av = cur.avmin | (cur.avmin == 0);/s->av = brk == 6 ? 0 : cur.avmin | (cur.avmin == 0);/"
g range "$Q s/if (zc.n) .*/&\n    if (brk == 7) { s->qlo = 0.0f; s->qhi = 3.0e38f; }/"
g window "$Q s/w\[2\] = y - 2.0f/w[2] = y - (brk == 8 ? -60.0f : 2.0f)/"
g seen "$R s/sn->tr_seen = 1/sn->tr_seen |= brk != 9/"
g reads "$R s/if (cur.reads) {/if (cur.reads \&\& brk != 10) {/"
g close "$C s/vq_end = ta_cnt\[l\]/vq_end = brk == 11 ? 0 : ta_cnt[l]/"
g last "$C s/strip_last = k->last/strip_last = k->last - (brk == 12 ? 8 : 0)/"
g regs "$G s/gs.a = f\[7\] & 255;/if (brk != 13) &/"
g orth "$A s/if (s->r->orth) {/if (s->r->orth \&\& brk != 14) {/"
g turn "$A s/s->yu = s->r->xu \* k->ua;/s->yu = s->r->xu * (brk == 15 ? 1.5f : k->ua);/"
g prim "$T s/ frame_prims += nt;/ if (brk != 16) frame_prims += nt;/"
g fog "$R s/s->fns\[fog != 0\]/s->fns[brk != 17 \&\& fog != 0]/"
g scene "$Q s/ | (seg_scn\[seg\] != T->open)/ | (brk != 18 \&\& seg_scn[seg] != T->open)/"
g late "$R s/if (__builtin_expect(strm_done, 0)) late_tr();/if (brk != 19 \&\& strm_done) late_tr();/"
g order "$R s/0)) strm_order();/0) \&\& brk != 20) strm_order();/"
g list "$Q s/ \&\& run_ended(T)) return 0;/ \&\& brk != 21 \&\& run_ended(T)) return 0;/"
g step "$R s/if (__builtin_expect(rs_z != 1.0f, 0)) {/if (brk != 22 \&\& rs_z != 1.0f) {/"
g rows "$R s/c->fb \*= zi; s->mr = NULL;/c->fb *= zi; if (brk != 23) s->mr = NULL;/"
g room "$Q s/ | (fr - g < need + 16)/ | (brk != 24 \&\& fr - g < need + 16)/"
