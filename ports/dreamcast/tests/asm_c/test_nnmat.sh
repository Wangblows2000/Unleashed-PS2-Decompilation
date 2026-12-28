#!/bin/sh
# Host check of the NN material setup native exact replacement (src/platform/dc_nnmat.c) against the original binary:
# 0x52AF30 and its inlined leaves = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink; game argmask rows), run side by side with the native code (tests/asm_c/test_nnmat.cpp);
# the out-of-line callees are recording stubs.
# The packet form of the set-up (-DGP_NO_REC); the registers as records, what the game runs: gp_rec.sh.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_nnmat.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_nnmat: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_nnmat.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0052AF30', '005246B0', '00523BC0', '00528130', '00527F50', '00527EB0']
stub = {'00531770', '00529DB0', '00529C50', '00536420', '005242A0', '00524A50', '00520B00', '00536940', '00536390', '005363A0', '005363B0', '005363C0',
        '005363D0', '00536410', '00538210', '0052AAC0', '0052A450'}   # recording stubs in the harness
dsrc = {}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# build/game/argmask_eff.txt rows of the closure ('k': callee keeps v0; 0x538270 takes a2 / a3 as 64-bit, as in the game build)
printf 'func_0051E4D0 1 0 0 - k\nfunc_00523BC0 0 0 0 -\nfunc_00529C50 0 4 0 -\nfunc_00529DB0 1 0 0 -\nfunc_0052A450 2 8 0 -\nfunc_0052AAC0 8 8 0 -\nfunc_0052AF30 8 8 0 -\nfunc_0052C090 0 0 0 -\nfunc_00531770 8 0 0 -\nfunc_00536390 1 0 0 -\nfunc_005363A0 1 0 0 -\nfunc_005363B0 0 0 0 -\nfunc_005363C0 1 0 0 -\nfunc_005363D0 1 0 0 -\nfunc_005363E0 3 0 0 - k\nfunc_00536410 1 0 0 -\nfunc_005381A0 3 0 0 -\nfunc_00538210 1 0 0 -\nfunc_00538270 4 0 0 a2,a3 k\n' > $T/masks.txt
printf 'func_005246B0 8 8 0 -\nfunc_00523C60 0 0 0 -\nfunc_00536420 1 0 0 -\nfunc_005242A0 1 0 0 -\nfunc_00524A50 1 8 0 -\nfunc_00520A90 1 0 0 -\nfunc_00520B00 1 0 0 -\nfunc_00536940 0 0 0 -\n' >> $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
printf 'func_00536370 0 4 0 -\nfunc_00528130 1 0 0 -\nfunc_00527F50 4 0 0 -\nfunc_00527EB0 1 0 0 -\n' >> $T/masks.txt
S=src/game/asm_c/state_update_00523BC0.cpp
sed 's/func_00523BC0/nat_00523BC0/' $S > $T/s.cpp
CXX="g++ -DGP_NO_REC -Isrc/platform -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H=""; for f in tests/asm_c/test_nnmat.cpp $T/m_*.cpp $T/s.cpp; do o=$T/${f##*/}.o; $CXX -c -o $o $f; H="$H $o"; done   # once; a mutant compiles only the native and links
H="$H -x c"
# the original asks for the packet (0x5363B0, no effect) also where it then leaves it as it is; the port does not: put back here, the recording stub answers with random words
N=$T/nat.c
sed 's/else if (s0) func_00536390(s2);/else if (s0) { extern uint32_t func_005363B0(void); func_00536390(s2); func_005363B0(); }/' src/platform/dc_nnmat.c > $N
if cmp -s src/platform/dc_nnmat.c $N; then echo "test_nnmat: 0x5363B0 not put back"; exit 1; fi
$CXX -o $T/t $H $N
$T/t
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $N > $T/mut.c
  if cmp -s $N $T/mut.c; then echo "test_nnmat: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m 4000 > $T/mut.out; then echo "test_nnmat: negative control ($1) FAILs as required"
  else echo "test_nnmat: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "flush 0x4E table index" 's/TAB64 + (NM_W(0x00768C84u) << 3)/TAB64 + (NM_W(0x00768C84u) << 2)/'
neg "GIF tag" 's/t\[0\] = n | 0x8000u;/t[0] = n | 0x8001u;/'
neg "state word written only on a change" 's/if (s1 != l\[l97C\]) { nm_gs(b, s1, 0);/if (1) { nm_gs(b, s1, 0);/'
neg "lit second layer" 's/dc_gp_lit(1, s3 + 0x70);/dc_gp_lit(0, s3 + 0x70);/'
neg "lit from the word" 's/if (__builtin_expect(s5, 0)) dc_gp_lit/if (s0) dc_gp_lit/'
neg "alpha entry high byte" 's/e\[1\] = (x >> 16) \& 0xFF;/e[1] = (x >> 8) \& 0xFF;/'
neg "blend 0x2000 bit" 's/if (m_ == 0x2000) { NM_W(N938) = NM_W(N938) | 8;/if (m_ == 0x2000) { NM_W(N938) = NM_W(N938) | 4;/'
neg "layer-2 blend default" 's/default: NM_W(N938) = NM_W(N938) | 1; break;/default: break;/'
neg "0x52AAC0 t0" 's/lo, i + 1, t1, t2, t3, NM_F);/lo, i, t1, t2, t3, NM_F);/'
neg "mode 1 default material forced" 's/s2 = 0x0076B650u; s1 = 0x400; s0 = 1;/s2 = 0x0076B650u; s1 = 0x400;/'
neg "mode 0x80 colour args" 's/func_00529C50(0.0f, 0.0f, 1.0f,/func_00529C50(0.0f, 0.0f, 0.0f,/'
neg "unchanged-object return value" 's/if (!s0 \&\& NM_W(s4) == NM_W(s4 + 4)) return 1;/if (!s0 \&\& NM_W(s4) == NM_W(s4 + 4)) return 0;/'
neg "0x89C940 condition" 's/(!n\[n920\] \&\& g\[g1C\])/g[g1C]/'
neg "mode 0x20 trailing GS write" 's/    if (__builtin_expect(s6, 0)) nm_gs(b, 0, 0);/    ;/'
neg "two-layer state 0x200" 's/| 0x200) \& m;/) \& m;/'
neg "packet index bump" 's/g\[gI\] = i + 3;/g[gI] = i + 2;/'
neg "0x531770 material forced" 's/s3 = 0x008728C0u; s0 = 1;/s3 = 0x008728C0u; s0 = 0;/'
neg "5246B0 state word" 's/uint32_t c = (NM_W(0x00873E24u) \& ~(m40 \& 0x20))/uint32_t c = NM_W(0x00873E24u)/'
neg "5246B0 forced colours" 's/if (forced) func_00536390(m); else/if (NM_W(a0 + 0x38)) func_00536390(m); else/'
neg "5246B0 Z write state" 's/else if (l\[l958\] != 1)/else if (!l[l958])/'
neg "5246B0 two layers" 's/if (__builtin_expect(fl \& 0x800, 0)) {/if (fl \& 0x400) {/'
neg "5246B0 blend word" 's/NM_W(G_C90) = 0x0076B530u;/;/'
neg "5246B0 packet place" 's/#define PKT2   0x0089C9C0u/#define PKT2   0x0089C9D0u/'
neg "5246B0 table" 's/e\[8\] = lo;/e[8] = NM_W(TAB64);/'
neg "5246B0 0x89C940" 's/if (!g\[g24\]) v =/v =/'
H0=$H
negs() {   # the same for func_00523BC0
  sed "$2" $T/s.cpp > $T/s_mut.cpp
  if cmp -s $T/s.cpp $T/s_mut.cpp; then echo "test_nnmat: negative control ($1) did not apply"; exit 1; fi
  $CXX -c -o $T/s_mut.o $T/s_mut.cpp; H=$(echo "$H0" | sed "s#$T/s.cpp.o#$T/s_mut.o#")
  if $CXX -o $T/m $H $N && ! $T/m 4000 > $T/mut.out; then echo "test_nnmat: negative control ($1) FAILs as required"
  else echo "test_nnmat: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  H=$H0
}
neg "light kept as sent" 's/^        l\[l960\] = v;$//'
neg "factors without light" 's/if (!v) { a = f\[0\];/if (v) { a = f[0];/'
neg "the factors' third word" 's/c = f\[2\];/c = f[1];/'
neg "fog only without light" 's/if (!v \&\& (v = n\[n91C\])/if ((v = n[n91C])/'
neg "Z write state 2" 's/NM_W(0x0089C8F4u) ? 2u/NM_W(0x0089C8F4u) ? 0u/'
neg "depth test bits" 's/(NM_TEST2 \& ~6u)/(NM_TEST2 \& ~7u)/'
neg "alpha reference" 's/(a2 \& 0xFF) << 4/(a2 \& 0x7F) << 4/'
neg "ZBUF table place" 's/nm_pair(GP_K_ZBUF, TAB64 + (a0 << 3))/nm_pair(GP_K_ZBUF, TAB64)/'
neg "second context" 's/e\[2\] = r + i;/e[2] = r;/'
negs "523BC0 fog only without light" 's/if (!v \&\& (v/if ((v/'
negs "523BC0 flag cleared" 's/func_00536940(); W(0x0089C69Cu) = 0;/func_00536940();/'
