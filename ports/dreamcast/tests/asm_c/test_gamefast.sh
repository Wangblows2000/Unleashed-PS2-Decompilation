#!/bin/sh
# Host check of the native game-function replacements in src/platform/dc_gamefast.c against the original binary:
# each original (and its callees) = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), or mips2c of the decomp asm fallback, run side by side with the native code on random,
# structured and exhaustive inputs (tests/asm_c/test_gamefast.cpp, test_gamefast_task.cpp). Negative controls
# (one per replaced function) must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_gamefast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gamefast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_gamefast.XXXXXX); trap 'rm -rf $T' EXIT   # on disk: /tmp is a shared RAM tmpfs
for a in 001FF820 001FF930 001FF940 001FF9A0 001E8710 002003A0 0028A8B0 001EF830 001FF1D0 001FF6F0 001FF5E0 001FF6B0 0060C890 0060CB60 0060A860 006093C0 00289BA0 00289F10 0028D560 0028D5D0 001F7B00 002EA850 002EA860 002D97D0 002EA8B0 002EA8A0 001F7C00 001F7C60 00109E00 0010BBE0 0010C0E0 0010C8A0 000FEA60 00509500 005096A0 005465C0 005469F0 00547380 0028C0A0 0028C150 0028C200 0028C810 00537B60 00525A30 00363200 00363560 003636C0 003634A0 003634E0 00363520 001F9760 00587280 001F3360 001F3260 00611EC0 0039BAD0 0039B210 0039B390 0039B450 0039B510 0039B850 0039B730 0039B970 0039B9F0 0039B6B0 0039B9B0 0039BA60 00399E10 00399E70 00399D50 00399DB0 00630FE0 0062F5E0 005F3840 005CABB0 005D46C0 0054CCD0 0054F7E0 0054F760 0054F8E0 00636AB0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
done
cp ../../src/asm/asm_func_000E48A0.cpp $T/a_000E48A0.cpp
cp ../../src/gameplay/Matrix4_Multiply_005184C0.cpp $T/a_005184C0.cpp
cp ../../src/asm/asm_func_000D71D0.cpp $T/a_000D71D0.cpp
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  # MIPS stack frames from the harness' low-memory stack (the translated code keeps sp as a u32)
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
# binary above the PS2 window (test_gamefast_task.cpp maps 0x00700000-0x01100000 at its own address)
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
# the harness and the translations compiled once; each run and negative control compiles only dc_gamefast.c (or its
# mutant) and links
mkdir -p $T/o
for f in tests/asm_c/test_gamefast.cpp tests/asm_c/test_gamefast_task.cpp $T/m_*.cpp; do b=${f##*/}; $CXX -c -o $T/o/${b%.cpp}.o $f; done
H="$T/o/*.o -x c"
# CSD cast walk: the native skips redraws that change nothing (tests/asm_c/test_csdscene.sh proves that rule on what is
# drawn); this exact test runs it with the rule taken out, so that everything else equals the original
cat > $T/csd.sed <<'EOS'
s/(!(S32(a0 + 0x140) \& CSD_PLACED) || /(1 || /
s/if (!s7 \&\& (gf_csd_vcol(a0) || !(S32(a0 + 0x140) \& CSD_TINTED)))$/if (!s7) v0 = func_0028A7D0(a0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); if (!s7)/
s/^        S32(a0 + 0x140) = S32(a0 + 0x140) | (v1 >> 17 .*$//
s/S32(node + 0x140) = S32(node + 0x140) | 1;/S32(node + 0x140) = 1;/
EOS
sed -f $T/csd.sed src/platform/dc_gamefast.c > $T/exact.c
[ "$(diff src/platform/dc_gamefast.c $T/exact.c | grep -c '^>')" = 4 ] || { echo "test_gamefast: the CSD rule is no longer where csd.sed takes it out"; exit 1; }
echo 'uint32_t dc_px_on; void dc_px_moved(uint32_t a, uint32_t b, uint32_t c) {} void dc_px_tie(uint32_t a, const uint32_t *b) {} void dc_px_ray(uint32_t a, uint32_t b, uint32_t c) {}' >> $T/exact.c   # no noted proxy moves (test_proxy.sh)
cat tests/asm_c/mat4_ref.c >> $T/exact.c   # Matrix4_Multiply in C, the reference of tests/mem/mat4_eq.c
$CXX -o $T/t $H $T/exact.c
$T/t
neg() {   # neg NAME TEST SED-EXPR: the mutant must fail (GF_ONLY=TEST runs only that function's test) (a hung mutant times out: caught)
  sed "$3" $T/exact.c > $T/mut.c
  if $CXX -o $T/m $H $T/mut.c && ! GF_ONLY=$2 timeout 300 $T/m > $T/mut.out; then echo "test_gamefast: negative control ($1) FAILs as required"
  else echo "test_gamefast: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
pos() {   # pos NAME TEST SED-EXPR: the variant must still pass (an internal limit made tiny exercises its rare path)
  sed "$3" $T/exact.c > $T/pos.c
  if ! cmp -s $T/pos.c $T/exact.c && $CXX -o $T/p $H $T/pos.c && GF_ONLY=$2 timeout 300 $T/p > $T/pos.out; then echo "test_gamefast: variant ($1) passes"
  else echo "test_gamefast: variant ($1) FAILED"; cat $T/pos.out 2>/dev/null | tail -3; exit 1; fi
}
pos "broadphase pending pair calls flushed every 2" a860 's/#define SAP_PEND 64u/#define SAP_PEND 2u/'
pos "float broadphase pending pair calls flushed every 1" 93c0 's/#define SAP_PEND 64u/#define SAP_PEND 1u/'
neg "comparator reads b" 1ff820 's/return (a\[\([0-3]\)\] & (x\([0-3]\) & -x[0-3])) != 0;/return (b[\1] \& (x\2 \& -x\2)) != 0;/'
neg "tint lane rounding" 28a8b0 's/0x00010001u/0x00000001u/'
neg "tint unrolled quad: destination stride 12" 28a8b0 '0,/for (int j = 0; j < 4; j++, s += st, d += st) \*(uint32_t \*)d = gf_tint/s/d += st) \*(uint32_t \*)d = gf_tint/d += 12) *(uint32_t *)d = gf_tint/'
neg "task walk: switch state in place, previous byte" task 's/ \*(int8_t \*)(uintptr_t)(s1 + 0xB6) = (int8_t)cur;//'
neg "task walk: switch state in place, second input" task 's/ || \*(const uint8_t \*)(uintptr_t)T32(0xB0) == 1;/;/'
neg "task walk: switch state in place, enable byte" task 's/if (T8(0xB4)) {/if (1) {/'
neg "ray filter: linked address of the thunk" rc 's/GF_IS(jt, func_001F3360, 0x001F3360u)/jt == 0x001F3360u/'
# not seen here: a linked address that the walk does not answer in place (gf_rm calls it directly, past the recorder; same result, slower)
neg "task walk ignores 0x20" task 's/if (!(fl \& 0x20)) GF_TK(s1, 0x08)/GF_TK(s1, 0x08)/'
neg "timer walk: a list in use is not noted" tt 's/^        dc_gf_timers = 1;$//'
neg "task walk: flags not read again after an update" task 's/if (may | called) fl = /if (called) fl = /'
neg "task walk: flags not read again after a call that said no" task 's/if (may | called) fl = /if (may) fl = /'
neg "task walk: the kind kept over another slot word" task 's/if (jt != jt_was) {/if (!jt_was) {/'
neg "task walk: the slot word kept per table (an overlay over it)" task 's/uint32_t jt_was = 0, kind = 0;/uint32_t jt_was = 0, kind = 0, vw = 0, jw = 0;/; s/const uint32_t jt = GF_VT(s1, 0x1C);/if (T32(0x1C) != vw) { vw = T32(0x1C); jw = GF_W32(vw + 0x1C); } const uint32_t jt = jw;/'
neg "task walk: childless test reads the sibling" task 's/if (!(fl \& 0x8000) \&\& GF_W32(s1 + 0x14))/if (!(fl \& 0x8000) \&\& GF_W32(s1 + 0xC))/'
neg "pair filter one-way" ktable 's/ | (q\[4\] & p\[0\])//'
neg "pair filter out of range" ktable 's/if (a >= n || b >= n) return __wrap_func_001FF1D0(a, b) ? 1 : __wrap_func_001FF1D0(b, a);/if (a > n || b > n) return 0;/'
neg "collidable filter key" ktable 's/GF_U32(a3 + 0x1C));/GF_U32(a3 + 0x18));/'
neg "endpoint insert on equal keys" sap 's/while (lo < GF_W16(p));/while (lo <= GF_W16(p));/'
neg "record fix-up threshold" sap 's/GF_ADJ(2, y1, y3);/GF_ADJ(2, x0, y3);/'
neg "broadphase packed overlap as 16-bit lanes" a860 's/return x | (x << 16); }/return x << 16; }/'
neg "broadphase min-up index step" a860 's/SAP_RUN(sap_minup_##AX, AX, MI, MA, 0, S16(f) = (uint16_t)(S16(f) - 1), 1)/SAP_RUN(sap_minup_##AX, AX, MI, MA, 0, S16(f) = (uint16_t)(S16(f)), 1)/'
neg "broadphase pending pair calls: a run's last dropped" a860 '/uint32_t sap_calls(/,/return v0;/s/i < n; i++/i + 1 < n; i++/'
neg "broadphase moving id at its final slot" a860 '0,/if (st.p != p0) S16(st.p + 2) = (uint16_t)id;/s///'
neg "broadphase axis-2 overlap reads" a860 's/g\[0\] = S16(h + 4); g\[1\] = S16(h);/g[0] = S16(h); g[1] = S16(h + 4);/'
neg "float broadphase: max bounds take the min offsets" 93c0 's/sap_q(b + 0x10, a0 + 0x50, a0 + 0x60, 0) | 1u/sap_q(b + 0x10, a0 + 0x40, a0 + 0x60, 0) | 1u/'
neg "float broadphase: upper clamp" 93c0 's/    v = v < c1 ? v : c1;/    ;/'
neg "float broadphase: lower clamp" 93c0 's/    v = v <= c2 ? c2 : v;/    ;/'
neg "float broadphase: key shift" 93c0 's/return (w.u >> 7) \& 0xFFFFu;/return (w.u >> 8) \& 0xFFFFu;/'
neg "float broadphase: z axis scale" 93c0 's/sap_q(b, a0 + 0x40, a0 + 0x60, 8) \& 0xFFFEu,/sap_q(b, a0 + 0x40, a0 + 0x5C, 8) \& 0xFFFEu,/'
neg "float broadphase: min keys even" 93c0 's/{ sap_q(b, a0 + 0x40, a0 + 0x60, 0) \& 0xFFFEu,/{ sap_q(b, a0 + 0x40, a0 + 0x60, 0),/'
neg "CSD parent bit mask" csd 's/S32(node + 0x7C) = w | (S32(parent + 0x7C) \& 0x78000u);/S32(node + 0x7C) = w | (S32(parent + 0x7C) \& 0x70000u);/'
neg "CSD +0x40 compare unordered" csd 's/if (!(f20 == f0))/if (f20 < f0 || f20 > f0)/'
neg "CSD sibling depth" csd 's/a7, flags, depth, GF_FREST);/a7, flags, 1, GF_FREST);/'
neg "CSD node stack capacity" csd 's/!(S32(vec) < size + 1)/!(S32(vec) < size)/'
neg "CSD node stack previous top" csd 's/S32(CSD_STK + 4) = S32(S32(vec + 8) + (S32(vec + 4) << 2) - 4);/S32(CSD_STK + 4) = S32(S32(vec + 8) + (S32(vec + 4) << 2) - 8);/'
neg "Matrix4 ACC state" m4 's/if ((j) == 3) dc_vu0_acc\[l\] = a;/if ((j) == 3) dc_vu0_acc[l] = a + m3##l * b3;/'
neg "Matrix4 lqc2 alignment" m4 's/(a1 \& ~15u)/(a1)/'
neg "Matrix4 single rounding of a product + sum" m4 's/a = a + m2##l \* b2;/a = (float)((double)a + (double)m2##l * b2);/'
neg "switch state previous byte" sw 's/    S8(o + 0xE) = S8(o + 0xD);/    (void)0;/'
neg "switch state re-read after the virtual" sw 's/        if (S8(o + 0xD)) { GF_W32(a0 + 0x54)/        if (v) { GF_W32(a0 + 0x54)/'
neg "timer pre-scan expiry at t == dt" tt 's/!(GF_F32(n + 8) - f12 <= 0.0f)/!(GF_F32(n + 8) - f12 < 0.0f)/'
neg "timer tree increment leftmost descent" tt 's/    if (r) { while ((l = S32(r))) r = l; return r; }/    (void)l; if (r) return r;/'
neg "timer tree successor after an expiry" tt 's/^                nx = gf_tree_next(i);/                ;/'
neg "texture-swap search lane order" tx 's/return s0 ? n : s1 ? n1 : s2 ? n2 : n3;/return s0 ? n : s2 ? n2 : s1 ? n1 : n3;/'
neg "texture-swap search lane-3 match taken as the end" tx 's/return s0 ? n : s1 ? n1 : s2 ? n2 : n3;/return s0 ? n : s1 ? n1 : s2 ? n2 : e;/'
neg "texture-swap search lane-2 key word" tx 's/k2 = S32(n2 + 0x10)/k2 = S32(n2 + 0xC)/'
neg "texture-swap value lookup past the end" tx 's/return n == e ? 0 : S32(n + 0x1C);/return S32(n + 0x1C);/'
neg "texture-swap memo kept over a list change" tx 's/{ gf_tx_list = 0; return __real/{ return __real/'
neg "texture-swap memo key check" tx 's/if (n \&\& S32(n + 0x10) == key) return n;/if (n) return n;/'
neg "texture-swap cached pair" tx 's/S32(a0 + 0x10) == a2) return 1;/S32(a0 + 0x10) != a2) return 1;/'
neg "wavelet decode 16-bit fill byte order" hk1 's/            if (U8M(mp) \& m) { U8M(a2) = (uint8_t)lo; U8M(a2 + 1) = (uint8_t)hi; a2 += 2; }/            if (U8M(mp) \& m) { U8M(a2) = (uint8_t)hi; U8M(a2 + 1) = (uint8_t)lo; a2 += 2; }/'
neg "wavelet decode bit-count wrap" hk1 's/                t0 = (s0 + U8M(a1)) \& 0xFF;/                t0 = (s0 + U8M(a1)) \& 0x7F;/'
neg "wavelet dequantise VU0 ACC minus VF0 * VF0.w" hk2 's/const float a = vf\[l\] + b7; c\[l\] = a - vf\[l\] \* vf\[3\];/const float a = vf[l] + b7; c[l] = a;/'
neg "wavelet dequantise VU0 base rounding" hk2 's/            const float base = 0.5f \* f3 + F32M(s1 + 8);/            const float base = (0.5f + F32M(s1 + 8) \/ f3) * f3;/'
neg "wavelet inverse lifting rounding" hk3 's/F32M(s2 + 4 \* i) + -0.25f \* (F32M(hi + 4 \* i - 4) + F32M(hi + 4 \* i));/F32M(s2 + 4 * i) + (-0.25f * F32M(hi + 4 * i - 4) + -0.25f * F32M(hi + 4 * i));/'
neg "wavelet inverse interleave a3" hk3 's/v0 = func_005470A0(s2, s2, s << 1, s - 9,/v0 = func_005470A0(s2, s2, s << 1, s - 8,/'
neg "CSD update busy node" cu 's/^            if (S32(node + 0x20)) continue;.*$//'
neg "CSD update kind 3" cu 's/            if (kind == 2) func_0028C400(a0, cast, a1, a2, node);/            if (kind >= 2) func_0028C400(a0, cast, a1, a2, node);/'
neg "packet close callback total" pk 's/    if (S32(a0) \& 0x80) return func_00537AE0(a0, tot, sz);/    if (S32(a0) \& 0x80) return func_00537AE0(a0, al, sz);/'
neg "packet close REF chain reset" pk 's/        S32(v1 + 0x28) = 0;/        (void)0;/'
neg "GS point packet unsigned conversion split" gp 's/    if (c <= f) { const float d = f - c; return (uint32_t)(int32_t)d | 0x80000000u; }/    (void)c;/'
neg "GS point packet EE division" gp 's/        if (!S32(0x00873CD0u)) f20 = gf_ee_divf(1.0f, f20);/        if (!S32(0x00873CD0u)) f20 = 1.0f \/ f20;/'
neg "GS point packet sprite alpha rounding" gp 's/                c0 = ((c >> 24) + 1) >> 1;/                c0 = (c >> 24) >> 1;/'
neg "GS point packet colour kept from another point" gp 's/            if (c != last) { last = c; c0 = c >> 24;/            if (!last) { last = c; c0 = c >> 24;/'
neg "switch-box notify order" po 's/    for (int32_t i = 0; i < 0x80; i++) {/    for (int32_t i = 0x7F; i >= 0; i--) {/; s/ i += 31; continue;/ continue;/'
neg "switch-box group skip without the hit bytes" po 's/            if (!(c\[0\] | c\[1\].*c\[7\])) {/            (void)c; {/'
neg "switch-box bit re-read after the notify" po 's/        const int st = (S32(w) \& m) != 0;/        const uint32_t w0 = S32(w); const int st = (w0 \& m) != 0;/; s/                S32(w) = S32(w) | m;/                S32(w) = w0 | m;/'
neg "switch-box decomp NaN sphere compare" po 's/    if (dx \* dx + dy \* dy + dz \* dz > F32M(e + 0x14)) return 0;/    if (!(dx * dx + dy * dy + dz * dz <= F32M(e + 0x14))) return 0;/'
neg "switch-box list: radius left out" po 's/> 2.0001f \* (F32M(e + 0x14) + m2)) continue;/> m2) continue;/'
neg "switch-box list: used beyond its reach" po 's/ po.m2 = m2 \* 0.9999f;/ po.m2 = m2 * 9.0f;/'
neg "switch-box list: kept over a new setup" po 's/^    memset(&po, 0, sizeof po);$//'
neg "switch-box list: last hits not cleared" po 's/^        if (wr) for (uint32_t k = 0; k < po.t\[d\].nh; k++) .*$//'
neg "switch-box list: tables mixed" po 's/    const int s = po.t\[0\].t == t ? 0 : po.t\[1\].t == t ? 1 : -1;/    const int s = po.t[0].t ? 0 : -1;/; s/ po.t\[s\].q == q \&\&//'
neg "switch-box list: too many hits forgotten" po 's/ \&\& po.t\[s\].nh <= PO_HIT));/));/; s/k < po.t\[d\].nh; k++) S32/k < po.t[d].nh \&\& k < PO_HIT; k++) S32/'
neg "vec3 copy loads before stores" po 's/^    S32(d) = S32(s);$/    const uint32_t x0 = S32(s), x1 = S32(s + 4), x2 = S32(s + 8); S32(d) = x0; S32(d + 4) = x1; S32(d + 8) = x2; return;/'
neg "ray transform fused madd" rc 's/        F32M(d + 4 \* r) = acc + dz \* F32M(t + 0x10 \* r + 8);/        F32M(d + 4 * r) = __builtin_fmaf(dz, F32M(t + 0x10 * r + 8), acc);/'
neg "ray filter hkBool ignored" rc 's/            hit = (int8_t)gf_rc_ret\[0\];/            hit = 1;/'
neg "ray from point re-read" rc 's/            gf_rc_point(a0 + 0x20, S32(a0 + 4), t);/            gf_rc_point(a0 + 0x20, in, t);/'
neg "ray castRay plain resolve" rc 's/            gf_ic(\&gf_ic_rc, js)(/            gf_ic_w(\&gf_ic_rc, js, 0)(/'
neg "sweep castRay DDA fraction min (NaN)" axs 's/                        if (!(f20 < f)) f20 = f;/                        if (f < f20) f20 = f;/'
neg "sweep castRay crossed nibbles back" axs 's/^        if (keep || r < (int32_t)S32(in + 0x10) - 1)$/        if (0)/'
neg "sweep castRay crossed nibbles back before the next cast" axs 's/^        if (keep || r < (int32_t)S32(in + 0x10) - 1)$/        if (r < (int32_t)S32(in + 0x10) - 1)/'
neg "sweep castRay kept marks forward" axs 's/for (uint32_t w; !(qv < ((w = S32(e)) \& 0xFFFFu)); e += 4)/for (uint32_t w; qv > ((w = S32(e)) \& 0xFFFFu); e += 4)/'
neg "sweep castRay kept marks backward" axs 's/for (uint32_t w; qv < ((w = S32(e - 4)) \& 0xFFFFu); e -= 4)/for (uint32_t w; qv <= ((w = S32(e - 4)) \& 0xFFFFu); e -= 4)/'
neg "sweep castRay kept marks of other lists" axs 's/ \&\& sw_last.d == S32(ax)//; s/keep \&\& dc_sw_key == sw \&\& sw_last.n == nobj/keep \&\& sw_last.n == nobj/'
neg "sweep castRay negative direction start" axs 's/            if (f8 < 0.0f) { stp\[k\] = -4; cur\[k\] -= 4; }/            if (f8 < 0.0f) { stp[k] = -4; }/'
neg "sweep castRay handle skip flag" axs 's/                if (U8M(s0 + j) != 0x77 || (S32(s6 + 0xC + 16 \* j) \& 1)) continue;/                if (U8M(s0 + j) != 0x77) continue;/'
neg "sweep castRay backward walk compare" axs 's/            while (qv < S16(t1)) { const uint32_t b = bytes + S16(t1 + 2); t1 -= 4; U8M(b) = (uint8_t)(U8M(b) ^ mb); }/            while (qv <= S16(t1)) { const uint32_t b = bytes + S16(t1 + 2); t1 -= 4; U8M(b) = (uint8_t)(U8M(b) ^ mb); }/'
neg "sweep castRay forward 4-step object" axs '/GF_PREF(t1 + 64);/,/t1 += 16;/s/U8M(bytes + (w3 >> 16)) ^= (uint8_t)mb;/U8M(bytes + (w2 >> 16)) ^= (uint8_t)mb;/'
neg "sweep castRay backward 4-step object" axs '/GF_PREF(t1 - 64);/,/t1 -= 16;/s/U8M(bytes + (w3 >> 16)) ^= (uint8_t)mb;/U8M(bytes + (w2 >> 16)) ^= (uint8_t)mb;/'
neg "MOPP ray rescale w lane" ray 's/NF(s1 + 0x1C) = (NF(s1 + 0x1C) - z) \* f4;/NF(s1 + 0x1C) = (NF(s1 + 0x1C) - f1) * f4;/'
neg "sweep castRay DDA endpoint step direction" axs 's/                e += sa;/                e += 4;/'
neg "sweep castRay DDA crossed object" axs 's/const uint32_t w = S32(e), id = w >> 16, b = bytes + id;/const uint32_t w = S32(e), id = w \& 0xFFFFu, b = bytes + id;/'
neg "sweep castRay candidate scan byte 0" axs 's/    uint32_t k = 0x01010101u, m = 0x08080808u;/    uint32_t k = 0x01010101u, m = 0x08080800u;/'
neg "sweep castRay candidate handle offset" axs 's/            const uint32_t s6 = s6b + ((s0 - bytes) << 4);/            const uint32_t s6 = s6b + ((s0 - bytes) << 2);/'
neg "sweep castRay DDA axis toggle mask" axs 's/            const uint32_t mask = (1u << (a + 4)) \& 0xFF;/            const uint32_t mask = (1u << (a + 4)) \& 0x3F;/'
neg "NN rotation arc constant" nnm 's/        float c; { const uint32_t u = 0x403504F3u; memcpy(\&c, \&u, 4); }/        float c; { const uint32_t u = 0x403504F4u; memcpy(\&c, \&u, 4); }/'
neg "NN scale key end flag" nnm 's/    if (!(t < NF(ch + 8)) \&\& !(S16(ch + 2) \& 0x2000u)) {/    if (!(t < NF(ch + 8))) {/'
neg "NN key advance compare" nnm 's/        } while (NF(ch + 8) <= t);/        } while (NF(ch + 8) < t);/'
neg "NN rotation dot sign flip" nnm 's/        if (dot < 0.0f) {/        if (dot < -1.0f) {/'
neg "NN cubic subtraction order" nnm 's/        c = c - m0; c = c - m1;/        c = c - (m0 + m1);/'
neg "NN rotation v0" nnm 's/                              : (v0 = func_0039B6B0(/                              : (func_0039B6B0(/'
neg "NN bone count after reset" nnm 's/    const int32_t n = (int32_t)S32(S32(mo + 4) + 0xC);/    const int32_t n = (int32_t)S32(md + 0xC);/'
neg "NN rotation blend weights" nnm 's/        f7 = w0 \* n; f6 = w1 \* n;/        f6 = w0 * n; f7 = w1 * n;/'
neg "NN rotation key end flag" nnm 's/    if (!(t < NF(ch + 8)) \&\& !(S16(ch + 2) \& 0x800u)) {/    if (!(t < NF(ch + 8))) {/'
neg "NN linear blend" nnm 's/    const float acc = p1 \* u, om = 1.0f - u;/    const float acc = p0 * u, om = 1.0f - u;/'
neg "MOPP diagonal plane offset" mopp 's/        case 0x1C: hi = (int32_t)(MQ_PB(1) \* 3u - 0x1FEu);/        case 0x1C: hi = (int32_t)(MQ_PB(1) * 3u - 0x1FDu);/'
neg "MOPP diagonal difference axes" mopp 's/            mx = (int32_t)(S32(q + 0x14) - S32(q + 0x08)); mn = (int32_t)(S32(q + 0x04) - S32(q + 0x18)); goto diag;/            mx = (int32_t)(S32(q + 0x14) - S32(q + 0x18)); mn = (int32_t)(S32(q + 0x04) - S32(q + 0x08)); goto diag;/'
neg "MOPP rescale arithmetic shift" mopp 's/            S32(cp + 0x10) = (uint32_t)((int32_t)S32(th + 0x20) >> r) - S32(cp + 0x20);/            S32(cp + 0x10) = (S32(th + 0x20) >> r) - S32(cp + 0x20);/'
neg "MOPP query copy-on-write" mopp 's/^    \*q = cp;$/    (void)cp;/'
neg "MOPP hit chunk mask" mopp 's/            const uint32_t h = key | ((s1 << 8) \& S32(th + 0x34));/            const uint32_t h = key | ((s1 << 7) \& S32(th + 0x34));/'
neg "MOPP hit array capacity mask" mopp 's/            if (S32(arr + 4) == (S32(arr + 8) \& 0x3FFFFFFFu))/            if (S32(arr + 4) == (S32(arr + 8) \& 0x7FFFFFFFu))/'
neg "MOPP 32-bit primitive offset sets" mopp 's/            gf_mq_cow(\&q, cp); S32(cp + 0x2C) = a; pc += 5; continue;/            gf_mq_cow(\&q, cp); S32(cp + 0x2C) += a; pc += 5; continue;/'
neg "MOPP 16-bit split left offset" mopp 's/            v0 = __wrap_func_00630FE0(th, q, (pc - off) + o1, s1,/            v0 = __wrap_func_00630FE0(th, q, (pc - off), s1,/'
neg "MOPP 24-bit cut compare" mopp 's/            if (b < umx) return v0;/            if (b <= umx) return v0;/'
neg "MOPP chunk jump stride" mopp 's/pc = S32(S32(th + 0x30) + 0x20) + (s1 << 9); continue;/pc = S32(S32(th + 0x30) + 0x20) + (s1 << 8); continue;/'
neg "MOPP double cut compare" mopp 's/            if (hi < mx) continue;/            if (hi <= mx) continue;/'
neg "MOPP v0 of the array grow" mopp 's/v0 = func_005484A0(arr, 4, key,/func_005484A0(arr, 4, key,/'
neg "ray clip lerp fused madd" ray 's/        NF(dst + k) = acc + t \* y;/        NF(dst + k) = __builtin_fmaf(t, y, acc);/'
neg "ray re-end ray ends swapped" ray 's/        e\[k >> 2\] = acc + f2 \* b;/        e[k >> 2] = f3 * b + f2 * a;/'
neg "ray re-end centre offset" ray 's/NF(s1 + 16 + k) = e\[k >> 2\] - NF(ci + 16 + k);/NF(s1 + 16 + k) = e[k >> 2] - NF(ci + k);/'
neg "ray near-child early-out compare" ray 's/                if (!(NF(s1 + 16 + 4 \* s0) < f24)) continue;/                if (!(NF(s1 + 16 + 4 * s0) <= f24)) continue;/'
neg "ray far-child early-out compare" ray 's/if ((int32_t)s0 < 3 \&\& !(NF(s1 + 16 + 4 \* s0) <= f25)) return v0;/if ((int32_t)s0 < 3 \&\& !(NF(s1 + 16 + 4 * s0) < f25)) return v0;/'
neg "ray split below compare" ray 's/        if (f6 < f24 \&\& f0 < f24) { pc += s7; continue; }/        if (f6 <= f24 \&\& f0 < f24) { pc += s7; continue; }/'
neg "ray split straddle compare" ray 's/        if (!(f0 <= f25) \&\& !(f6 <= f25)) continue;/        if (!(f0 < f25) \&\& !(f6 <= f25)) continue;/'
neg "ray split recursion child" ray 's/v0 = __wrap_func_0062F5E0(th, q, (pc - s6) + s7, lr,/v0 = __wrap_func_0062F5E0(th, q, pc, lr,/'
neg "ray double cut width" ray 's/f25 = 1.0f + f24;/f25 = 2.0f + f24;/'
neg "ray diagonal sum order" ray 's/case 0x19: { const float a = NF(s1 + 0) + NF(s1 + 4); f0 = NF(s1 + 8) + a;/case 0x19: { const float a = NF(s1 + 4) + NF(s1 + 8); f0 = NF(s1 + 0) + a;/'
neg "ray slab entry side" ray 's/if (!(f5 <= chi)) return v0; e = 0; }/if (!(f5 <= chi)) return v0; e = 1; }/'
neg "ray slab clip side" ray 's/const uint32_t d = s1 + ((1u - e) << 4);/const uint32_t d = s1 + (e << 4);/'
neg "ray slab 16-byte aligned copy" ray 's/tfr\[k\] = S32((s1 \& ~15u) + 4 \* k);/tfr[k] = S32(s1 + 4 * k);/'
neg "ray 24-bit slab offset" ray 's/clo = clo - off; chi = chi - off;/clo = clo - off; chi = chi + off;/'
neg "ray rescale query offset" ray 's/NF(lq + 0x04) = (NF(q + 0x04) + f2) \* f4;/NF(lq + 0x04) = (NF(q + 0x04) + f3) * f4;/'
neg "ray chunk jump stride" ray 's/pc = S32(S32(th + 0x10) + 0x20) + (chunk << 9);/pc = S32(S32(th + 0x10) + 0x20) + (chunk << 8);/'
neg "ray leaf chunk mask" ray 's/const uint32_t s1 = key | ((chunk << 8) \& S32(th + 0x68));/const uint32_t s1 = key | ((chunk << 8) | S32(th + 0x68));/'
neg "ray filter v0" ray 's/        v0 = gf_rm(S32(S32(flt) + 8))/        gf_rm(S32(S32(flt) + 8))/'
neg "ray hit early-out fraction" ray 's/S32(th + 0x54) = S32(S32(th + 0x58) + 0x10);/S32(th + 0x54) = S32(S32(th + 0x58) + 0x14);/'
neg "ray hit key stack" ray 's/S32(o3 + (S32(o3 + 0x40) << 2) + 0x20) = s1;/S32(o3 + (S32(o3 + 0x40) << 2) + 0x20) = key;/'
neg "ray collector fraction" ray 's/S32(th + 0x54) = S32(S32(th + 0x5C) + 4);/S32(th + 0x54) = S32(S32(th + 0x5C) + 8);/'
neg "ray once flag" ray 's/#define MR_ONCE 0x008A4D38u/#define MR_ONCE 0x008A4D3Cu/'
neg "simulate buffer max signed" tsm 's/        if (!((int32_t)v < (int32_t)v0)) v0 = v;/        if (!(v < v0)) v0 = v;/'
neg "simulate buffer element stride" tsm 's/(((S32(e + 0x50) << 7) + 0x90u)/(((S32(e + 0x50) << 6) + 0x90u)/'
neg "simulate buffer first element" tsm 's/    for (; i >= 0; i--) {/    for (; i > 0; i--) {/'
neg "entity AABB transform fused madd" cab 's/        const float s = acc + z \* NF(T + 0x20 + 4 \* j);/        const float s = __builtin_fmaf(z, NF(T + 0x20 + 4 * j), acc);/'
neg "entity AABB extent radius term" cab 's/for (uint32_t k = 0; k < 4; k++) e\[k\] = h\[k\] + g;/for (uint32_t k = 0; k < 4; k++) e[k] = h[k] + rr;/'
neg "entity AABB quantise NaN clamp" cab 's/    if (!(q < hi)) q = hi;/    if (q > hi) q = hi;/'
neg "entity AABB shift-by-4 threshold" cab 's/    while (!((int32_t)t < 0x800)) { t >>= 4; s += 4; }/    while (!((int32_t)t < 0x400)) { t >>= 4; s += 4; }/'
neg "entity AABB shift signed compare" cab 's/    while (!((int32_t)t < 0x100)) { t >>= 1; s += 1; }/    while (!(t < 0x100)) { t >>= 1; s += 1; }/'
neg "entity AABB record pivot" cab 's/                    x = x + pvx; y = y + pvy; z = z + pvz;/                    x = x + pvy; y = y + pvy; z = z + pvz;/'
neg "entity AABB record scale" cab 's/                    const float sc = NF(rv + 0x4C);/                    const float sc = NF(rv + 0x48);/'
neg "entity AABB record count signed" cab 's/                for (int32_t k = 0; k < nrec; k++) {/                for (uint32_t k = 0; k < (uint32_t)nrec \&\& k < 5; k++) {/'
neg "entity AABB transform add order" cab 's/        o\[j\] = NF(T + 0x30 + 4 \* j) + s;/        o[j] = NF(T + 0x30 + 4 * j) + acc;/'
neg "entity AABB entity min merge" cab 's/for (uint32_t k = 0; k < 4; k++) emn\[k\] = gf_cb_min(emn\[k\], mn\[k\]);/for (uint32_t k = 0; k < 4; k++) emn[k] = gf_cb_min(emn[k], lo[k]);/'
neg "entity AABB sweep low select" cab 's/for (uint32_t k = 0; k < 4; k++) lo\[k\] = gf_cb_min(mn\[k\], lo\[k\]);/for (uint32_t k = 0; k < 4; k++) lo[k] = gf_cb_max(mn[k], lo[k]);/'
neg "entity AABB single sweep negative part" cab 's/                slo\[k\] = lo\[k\] + ng;/                slo[k] = lo[k] - ng;/'
neg "entity AABB single sphere radius" cab 's/const float r = NF(E + 0x180), R = r + tol,/const float r = NF(E + 0x180), R = r,/'
neg "entity AABB rank order" cab 's/U8M(ch0 + (ix << 5) + 0x1F) = (uint8_t)(k + j);/U8M(ch0 + (ix << 5) + 0x1F) = (uint8_t)(k + 7 - j);/'
neg "entity AABB rank tail" cab 's/            for (; k < n; k++) U8M(ch0 + (S32(pb + 8 \* k + 4) << 5) + 0x1F) = (uint8_t)k;/            for (; k < n; k++) U8M(ch0 + (S32(pb + 8 * k + 4) << 5) + 0x1F) = (uint8_t)(k + 1);/'
neg "entity AABB allocator free check" cab 's/        if (pb == S32(A + 0x14))/        if (pb != S32(A + 0x14))/'
neg "entity AABB free a2 hi word" cab 's/mips_resolve_w(S32(S32(A) + 0x20), 0u, gf_cb_sgn(ra2), 0u)/mips_resolve_w(S32(S32(A) + 0x20), 0u, 0u, 0u)/'
neg "entity AABB enabled-check a2 hi word" cab 's/mips_resolve_w(S32(S32(cont) + 0x20), 0u, gf_cb_sgn(ra2), 0u)/mips_resolve_w(S32(S32(cont) + 0x20), 0u, 0u, 0u)/'
neg "entity AABB v0 after free" cab 's/            v0 = ((gf_fn)mips_resolve_w(S32(S32(A) + 0x20)/            ((gf_fn)mips_resolve_w(S32(S32(A) + 0x20)/'
neg "entity AABB 256 rank cap" cab 's/            for (uint32_t k = 0; k < 0x100; k++) U8M(ch0 + 0x20 \* k + 0x1F) = (uint8_t)k;/            for (uint32_t k = 0; k < n; k++) U8M(ch0 + 0x20 * k + 0x1F) = (uint8_t)k;/'
neg "entity AABB disabled sentinel" cab 's/S32(s4 + 8) = 0x7FFFFFFFu; S32(s4 + 0xC) = 0;/S32(s4 + 8) = 0x7FFFFFFFu; S32(s4 + 0xC) = 0x7FFFFFFFu;/'
neg "entity AABB tolerance half" cab 's/    const float tol = 0.5f \* NF(a0 + 4);/    const float tol = NF(a0 + 4);/'
neg "motion integrate gravity on type 9" rmi 's|if (ty != 9 && ty != 6)|if (ty != 6)|'
neg "motion integrate damping floor NaN" rmi 's|if (!(0\.0f <= d)) d = 0\.0f;|if (d < 0.0f) d = 0.0f;|'
neg "motion integrate inverse inertia IEEE division" rmi 's|gf_ee_divf(1\.0f, NF(M + 0xC0 + 4 \* j))|(1.0f / NF(M + 0xC0 + 4 * j))|'
neg "motion integrate limit includes w" rmi 's|fabsf(lin\[2\]) < l2))|fabsf(lin[2]) < l2 \&\& fabsf(lin[3]) < NF(MI_LIM + 12)))|'
neg "motion integrate reset vector" rmi 's|v\[k\] = NF(MI_ZERO + 4 \* k);|v[k] = 0.0f;|'
neg "motion integrate saved time" rmi 's|NF(M + 0x5C) = NF(a1);|NF(M + 0x5C) = NF(M + 0x6C);|'
neg "motion integrate linear clamp table index" rmi 's|const float m = NF(MI_VMAX + 4 \* U8M(M + 0xBC));|const float m = NF(MI_VMAX + 4 * U8M(M + 0xBD));|'
neg "motion integrate linear clamp sum order" rmi 's|const float s2 = lin\[0\] \* lin\[0\] + lin\[1\] \* lin\[1\], lsq = s2 + lin\[2\] \* lin\[2\];|const float s2 = lin[1] * lin[1] + lin[2] * lin[2], lsq = s2 + lin[0] * lin[0];|'
neg "motion integrate position w time" rmi 's|const float p3 = NF(a1 + 0xC);|const float p3 = NF(a1 + 0x8);|'
neg "motion integrate quaternion lq alignment" rmi 's|const uint32_t qa = (M + 0x80) & ~15u;|const uint32_t qa = M + 0x80;|'
neg "motion integrate angle cap 0.9" rmi 's|if (gf_mi_c(0x3F666666u) < lim) lim = gf_mi_c(0x3F666666u);|if (0) lim = 0;|'
neg "motion integrate cosine polynomial fused" rmi 's|dq\[3\] = b - c2 \* (gf_mi_c(0x3D35E52Au) \* c);|dq[3] = __builtin_fmaf(-c2, gf_mi_c(0x3D35E52Au) * c, b);|'
neg "motion integrate clamped angle kept" rmi 's|c = x = l2;|c = l2;|'
neg "motion integrate product cross sign" rmi 's|cx = dq\[1\] \* q\[2\] - dq\[2\] \* q\[1\]|cx = dq[2] * q[1] - dq[1] * q[2]|'
neg "motion integrate zero-norm quaternion" rmi 's|nsq == 0\.0f ? 0\.0f : gf_ee_rsqrtf(1\.0f, nsq)|gf_ee_rsqrtf(1.0f, nsq)|'
neg "motion integrate matrix element" rmi 's|R\[1\] = xy + zw;|R[1] = xy - zw;|'
neg "motion integrate centre w" rmi 's|NF(M + 0x4C) = p3 - 0\.0f;|NF(M + 0x4C) = 0.0f;|'
neg "motion integrate type 8 inertia scale" rmi 's|u\[j\] = (s + L\[2\] \* R\[3 \* j + 2\]) \* NF(M + 0xC0 + 4 \* j);|u[j] = (s + L[2] * R[3 * j + 2]);|'
neg "motion integrate type 8 angular w" rmi 's|S32(M + 0xEC) = 0;|(void)0;|'
neg "motion integrate type 8 angular NaN reset" rmi 's|if (asq != asq) gf_mi_reset(ang);|(void)0;|'
neg "motion integrate sticky counter" rmi 's|if (c == 256) { U8M(M + 9) = 255; slot = 2; }|if (c == 256) { U8M(M + 9) = 0; slot = 1; }|'
neg "motion integrate energy factor cap" rmi 's|if (1\.0f < d) d = 1\.0f;|(void)0;|'
neg "motion integrate energy maximum" rmi 's|if (NF(S + 0xC) <= e) NF(S + 0xC) = e;|NF(S + 0xC) = e;|'
neg "motion integrate info row stride" rmi 's|28u \* U8M(M + 0xBE)|32u * U8M(M + 0xBE)|'
neg "motion integrate packed decode bias" rmi 's|((pk >> 24) - 128u)|((pk >> 24) - 127u)|'
neg "motion integrate packed threshold slot" rmi 's|S16(P + 2 \* slot + 0x18)|S16(P + 2 * slot + 0x1A)|'
neg "motion integrate count saturation" rmi 's|((cur + 1u) - (cur >> 6))|(cur + 1u)|'
neg "motion integrate count high bits" rmi 's|U8M(a0 + slot + 293)|U8M(a0 + 293)|'
neg "motion integrate restart w word" rmi 's|S32(S + 0xC) = 0;|S32(S + 0xC) = w0;|'
neg "motion integrate pack scale lane" rmi 's|const float t = q \* NF(MI_QS + 4 \* k);|const float t = q * NF(MI_QS);|'
neg "motion integrate count maximum" rmi 's|m = a < b ? b : a;|m = a < b ? a : b;|'
neg "motion integrate type 7 processed" rmi 's|if (ty == 7) continue;|if (ty == 7) {}|'
neg "motion integrate restart position lq alignment" rmi 's|const uint32_t pa = (M + 0x60) & ~15u;|const uint32_t pa = M + 0x60;|'
neg "bp update stale compare signed" bpu 's|if (S32(e + 0x40) < S32(e + 0x30))|if ((int32_t)S32(e + 0x40) < (int32_t)S32(e + 0x30))|'
neg "bp update shift mask" bpu 's|const uint32_t sh = U8M(c + 0x2F) & 31u;|const uint32_t sh = U8M(c + 0x2F) \& 15u;|'
neg "bp update min byte lane" bpu 's|S32(s1 + 4) = S32(c + 0x24) - ((uint32_t)U8M(c + 0x2D) << sh);|S32(s1 + 4) = S32(c + 0x24) - ((uint32_t)U8M(c + 0x2E) << sh);|'
neg "bp update handle offset" bpu 's|S32(ph) = c + 0x14;|S32(ph) = c + 0x10;|'
neg "bp update 5CABB0 a3 register" bpu 's|v0 = func_005CABB0(S32(s3 + 0x6C), sp + 0x10C, 1, ra3,|v0 = func_005CABB0(S32(s3 + 0x6C), sp + 0x10C, 1, s3,|'
neg "bp update 5CABB0 t0 register" bpu 's|sp + 0x10C, 1, ra3, rt0,|sp + 0x10C, 1, ra3, t0,|'
neg "bp update 6153C0 a1 register" bpu 's|v0 = func_006153C0(ra0, ra1,|v0 = func_006153C0(ra0, 0,|'
neg "bp update allocator result" bpu 's|else { S32(A_ + 0xC) = ra2; dst = c_; } } while (0)|else { S32(A_ + 0xC) = ra2; dst = ra2; } } while (0)|'
neg "bp update allocator slow a2" bpu 's|if (S32(A_ + 0x18) < ra2) dst = gf_rm(S32(S32(A_) + 0x1C))(A_, ra1, ra2,|if (S32(A_ + 0x18) < ra2) dst = gf_rm(S32(S32(A_) + 0x1C))(A_, ra1, c_,|'
neg "bp update free a2 hi" bpu 's|mips_resolve_w(S32(S32(A_) + 0x20), 0u, gf_cb_sgn(ra2), 0u)|mips_resolve_w(S32(S32(A_) + 0x20), 0u, 0u, 0u)|'
neg "bp update counts signed" bpu 's|if ((int32_t)(S32(ad + 4) + S32(rm + 4)) > 0) {|if ((S32(ad + 4) + S32(rm + 4)) != 0) {|'
neg "bp update done byte wait" bpu 's|if (s7 != 0 && S8(s7) == 0) {|if (0) {|'
neg "bp update task shift" bpu 's|ra2 = S32(ad + 4) << 10;|ra2 = S32(ad + 4) << 9;|'
neg "bp update task result" bpu 's|if (S8(sp + 0xEC) == 0) {|if (S8(sp + 0xEC) != 0) {|'
neg "bp update world+0x70 null" bpu 's|if (ra3) ra3 += 8;|ra3 += 8;|'
neg "bp update owned flag" bpu 's|if (!(ra0 & 0x80000000u))|if (ra0 \& 0x80000000u)|'
neg "bp update owned free size" bpu 's|ra2 = (S32((arr) + 8) & 0x3FFFFFFFu) << 3;|ra2 = (S32((arr) + 8) \& 0x3FFFFFFFu) << 2;|'
neg "bp update entry timer second word" bpu 's|0x00779908u, 0x00779918u|0x00779908u, 0|'
neg "bp update end timer tag" bpu 's|0x00779948u|0x00779938u|'
neg "bp update return value" bpu 's|(void)ra0;|(void)ra0; v0 = 0;|'
neg "bp update AABB max order" bpu 's|S32(s1 + 0x10) = ra3; S32(s1 + 0x14) = ra1;|S32(s1 + 0x10) = ra1; S32(s1 + 0x14) = ra3;|'
neg "bp update broadphase removed array" bpu 's|rt0 = ad; rt1 = rm;|rt0 = ad; rt1 = ad;|'
neg "bp update AABB block size" bpu 's|BU_ALLOC_(v0, ((s4 << 5) + 0x10) & ~15u);|BU_ALLOC_(v0, ((s4 << 5) + 0xF) \& ~15u);|'
neg "bp update added size to 583770" bpu 's|ra2 = S32(ad + 4);|ra2 = S32(ad);|'
neg "bp update lock after broadphase" bpu 's|if (S32(ra0 + 0x10)) v0 = func_006153D0(|if (0) v0 = func_006153D0(|'
neg "bp update done-wait timer" bpu 's|0x008279D0u|0x008279C0u|'
