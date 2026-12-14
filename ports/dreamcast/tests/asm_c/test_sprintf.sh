#!/bin/sh
# Host check of the native sprintf / snprintf integer path (src/platform/dc_sprintf.c) against the original binary:
# sprintf 0x681230 / snprintf 0x681140 and every function they reach (bin2asm call closure, ~100 newlib functions) =
# tools/bin2asm.py + tools/mips2c.py of SLUS_218.46, run over the binary's own data image (tests/asm_c/test_sprintf.cpp).
# Functions the translation references but the closure does not define are traps. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_sprintf.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_sprintf: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_sprintf.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is a shared RAM tmpfs); KEEP=1 keeps it
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['00681230', '00681140']
while todo:
    a = todo.pop()
    if a in seen: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# 64-bit argument registers of the libgcc helpers on the integer path (vfprintf's digit loop: u64 % 10 = 0x687E60 ->
# 0x687E80, u64 / 10 = 0x687780 -> __udivmoddi4 0x687798, which reads both halves of a0 / a1 with dsra32 / dsll32).
# build/game/argmask.txt marks only 0x687E60 / 0x687E80 wide, so the game's translation of 0x687780 sign-extends a
# 32-bit dividend (vfprintf %u >= 2^31 and %d of INT_MIN print wrong digits on DC); the reference here is the EE.
printf 'func_00687780 5 0 0 a0,a1 w\nfunc_00687798 5 0 0 a0,a1 w\nfunc_00687E60 5 0 0 a0,a1 w\nfunc_00687E80 5 0 0 a0,a1 w\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for f in $T/m_*.cpp; do echo "$f"; done | xargs -P 4 -I{} sh -c 'g++ -O1 -w -fno-pie -fno-strict-aliasing -c {} -o {}.o'
g++ -O1 -w -fno-pie -fno-strict-aliasing -c tests/asm_c/test_sprintf.cpp -o $T/h.o
# references nothing in the closure defines: traps (data symbols of the mips2c runtime: plain zeroed storage)
: > $T/stub.cpp
$CXX -o $T/t $T/h.o $T/m_*.o -x c src/platform/dc_sprintf.c 2> $T/link.err || true
grep -o "undefined reference to \`[^']*'" $T/link.err | sed "s/.*\`\(.*\)'/\1/" | sort -u > $T/undef.txt || true
while read s; do
  case $s in
    dc_vu0_vf|dc_vu0_acc|dc_vu0_q|dc_vu0_i|dc_vu0_vi|dc_vu0_sink|dc_ee_sa) echo "extern \"C\" unsigned char $s[1024];" >> $T/stub.cpp ;;
    *) echo "extern \"C\" unsigned $s() { extern void h_trapped(const char *); h_trapped(\"$s\"); return 0; }" >> $T/stub.cpp ;;
  esac
done < $T/undef.txt
g++ -O1 -w -fno-pie -c $T/stub.cpp -o $T/stub.o
$CXX -o $T/t $T/h.o $T/m_*.o $T/stub.o -x c src/platform/dc_sprintf.c
echo "test_sprintf: $(ls $T/a_*.cpp | wc -l) translated functions, $(wc -l < $T/undef.txt) trapped references"
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_sprintf.c > $T/mut.c
  if cmp -s src/platform/dc_sprintf.c $T/mut.c; then echo "test_sprintf: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $T/h.o $T/m_*.o $T/stub.o -x c $T/mut.c && ! $T/m > $T/mut.out 2>&1; then echo "test_sprintf: negative control ($1) FAILs as required"
  else echo "test_sprintf: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "precision ignored for %d" 's/            sp_pad(s, dprec - size, sp_zeroes);/            (void)0;/'
neg "zero with precision 0 under # (hex)" 's/            if (uq || prec) {/            if (uq || prec || (flags \& F_ALT)) {/'
neg "%#.0o of zero empty" 's/            } else if (base == 8 \&\& (flags \& F_ALT)) \*--d = .0.;/            }/'
neg "%u read as signed" 's/            uq = args\[ai++\];/            uq = (uint32_t)(int32_t)(int16_t)args[ai++];/'
neg "0x prefix on zero" 's/(flags \& F_ALT) \&\& uq) {/(flags \& F_ALT)) {/'
neg "snprintf not truncated" 's/        uint32_t k = n < s->w ? n : s->w;/        uint32_t k = n;/'
neg "%h not narrowed" 's/            if (flags \& F_SHORT) v = (int16_t)v;/            (void)0;/'
neg "%% not padded" "s/        case '%': buf\[0\] = '%'; cp = buf; size = 1; sign = 0; break;/        case '%': buf[0] = '%'; cp = buf; size = 1; sign = 0; width = 0; break;/"
neg "%s source overlap guard" 's/            if (done \&\& s.src_lo\[i\] < out + done \&\& s.src_hi\[i\] > out) return -1;/            (void)done;/'
neg "format overlap guard" 's/        if (fmt < out + wn \&\& fe > out) return -1;/        (void)fe;/'
neg "stdio init check" 's/!imp || !SP_W32(imp + 0x38)) return -1;/!imp) return -1;/'
