#!/bin/bash
# call_eq.c on the host; then broken copies of dc_nnmesh_call, each must fail.  usage: tests/vu1/call_eq.sh
set -e
cd "$(dirname "$0")/../.."; T=$(mktemp -d "${TMPDIR:-/tmp}/call_eq.XXXXXX"); trap 'rm -r "${T:?}"' EXIT
one() {   # one SED: 0 = equal.  nm_rest by a stand-in that hashes its arguments: it is called with the same ones or not
    python3 - src/platform/dc_vu1.c $T/v.c "$1" <<'P'
import re, sys
s = open(sys.argv[1]).read(); i = s.index('static __attribute__((noinline)) uint32_t nm_rest('); j = s.index('{', i); k = s.index('\n}\n', j)
s = s[:j] + '{ rest_n++; hw(&t, 8); hw(&p, 8); state(); return nwords; ' + s[k + 1:]
s = s.replace('uint32_t dc_skin_mesh, dc_skin_more;', 'static uint32_t rest_n; static void hw(const void *, size_t); static void state(void);\nuint32_t dc_skin_mesh, dc_skin_more;', 1)
if sys.argv[3]:
    a, b = sys.argv[3].split('@'); i = s.index('uint32_t dc_nnmesh_call('); assert a in s[i:], a; s = s[:i] + s[i:].replace(a, b, 1)
open(sys.argv[2], 'w').write(s)
P
    [ $? = 0 ] || { echo 'CALL_EQ FAIL: control does not apply'; exit 1; }
    gcc -O1 -w -ffp-contract=off -DDC_VU1_NO_TRACE -DCASES=${CASES:-300000}u -DVU1_C="\"$T/v.c\"" -Isrc/platform -Isrc -Isrc/pvr tests/vu1/call_eq.c -Wl,--unresolved-symbols=ignore-all -no-pie -lm -o $T/t && $T/t > $T/log 2>&1; }
one "" && cat $T/log || { cat $T/log; echo "CALL_EQ FAIL"; exit 1; }
while read -r x; do if CASES=20000 one "$x"; then echo "CALL_EQ FAIL: not seen: $x"; exit 1; fi; done <<'X'
vif.dbf = ~c & 1@vif.dbf = c & 1
dc_vu1_glue.undo_n = 0@(void)0
kind != 2;@1;
&tb[c & 1]@tb
vif.base = 0;@
(uint32_t)(kind > 4)@0
if (kind == 4) memcpy@if (0) memcpy
DC_STRIP_LAYER2)) == DC_STRIP_LIT@DC_STRIP_LAYER2)) == 1234
DC_STRIP_LIT | DC_STRIP_TWO | DC_STRIP_LAYER2@DC_STRIP_LIT | DC_STRIP_LAYER2
| vif.mode | vif.mask@| vif.mode
if (rec) c@if (rec & 1) c
if (c | rec)@if (c)
(rec == 0) | (fam == 0)@1
X
echo "CALL_EQ PASS"
