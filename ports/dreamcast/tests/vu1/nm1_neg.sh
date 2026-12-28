#!/bin/sh
# Negative controls of tests/vu1/nm1_check.py: a converter with one fault in its new strips must be found.  usage (port root): sh tests/vu1/nm1_neg.sh MODEL.sno ...
# (models with a rigid, a skinned and a blending mesh, and one with a new strip over 26 vertices: stg075_o_C21, stg033_o_A01; for the mesh sets: stg161_o_D10, stg011_o_A12, stg075_o_C10; for the last one: DarkPhoenix_h); exit 1: the converter as it is differs, or a fault was not found
D=$(mktemp -d build/nm1_neg.XXXXXX) || exit 1; trap 'rm -r "$D"' EXIT; rc=0
mkdir -p "$D/assets/tools/sno" "$D/tests/vu1"; cp tests/vu1/nm1_check.py "$D/tests/vu1/"
run() { python3 -B "$D/tests/vu1/nm1_check.py" --jobs 1 "$@" > "$D/log" 2>&1; }
fresh() { cp assets/tools/sno/afs_plugin.py assets/tools/sno/strips.c "$D/assets/tools/sno/"; }
fresh; if run "$@"; then echo "nm1_neg: the converter as it is: 0 differing"; else echo "nm1_neg: the converter as it is DIFFERS"; tail -n 5 "$D/log"; exit 1; fi
neg() { # what, file, sed
    fresh; sed -i "$3" "$D/assets/tools/sno/$2"; if cmp -s "$D/assets/tools/sno/$2" "assets/tools/sno/$2"; then echo "nm1_neg: '$1' changes nothing"; rc=1; return; fi
    s=$1; shift 3; if run "$@"; then echo "nm1_neg: '$s' NOT FOUND"; rc=1; else echo "nm1_neg: '$s' fails as it must: $(grep -o 'AssertionError.*' "$D/log" | head -n 1)"; fi
}
neg "strips cut at an odd place" afs_plugin.py 's/range(0, len(r) - 2, VMAX - 2)/range(0, len(r) - 2, VMAX - 3)/' "$@"
neg "a triangle lost" afs_plugin.py 's/if len({place(V\[k\]) for k in t}) == 3: T.append(t)/if len({place(V[k]) for k in t}) == 3 and (len(T) != 7 or i): T.append(t)/' "$@"
neg "a blending mesh in any order" afs_plugin.py 's/if not free or len(T) < 3 else None/if len(T) < 3 else None/' "$@"
neg "a corner without its vertex" strips.c 's/if (x != b) { if (o) o\[n\] = x; n++; }/if (x != b \&\& !o) n++;/' "$@"
neg "a corner kept in order without its vertex" afs_plugin.py 's/(x, y, p), (x, c), 0)/(x, y, p), (c,), 0)/' "$@"
neg "triangles on one plane in any order" afs_plugin.py 's/, free, lambda v: v\[0\], sizes)/, free)/' "$@"
neg "largest u rounded down" afs_plugin.py 's/(x + k - 1) \/\/ k)) for x in big/x \/\/ k)) for x in big/' "$@"
neg "mesh sets that cover each other in any order" strips.c 's/if (!\*x) \*x = /if (0) *x = /' "$@"
neg "mesh sets of a sub-object that blends sorted" afs_plugin.py 's/ and not u(m + 0x44) \& 0x40 and/ and/' "$@"
neg "mesh sets of two nodes mixed" afs_plugin.py 's/e < n and node\[e\] == node\[k\]/e < n/' "$@"
neg "a mesh whose blend reads the background in any order" afs_plugin.py 's/return prmode \& 0x40 != 0 and not/return False and not/' "$@"
neg "a skinned sheet's two sides in any order" afs_plugin.py 's/L = levels(st, place) if free and new else/L =/' "$@"
neg "cones too narrow" strips.c 's/__builtin_ceil(l \* __builtin_sqrt(d < 1 ? 1 - d \* d : 0) + .01)/__builtin_floor(l * __builtin_sqrt(d < 1 ? 1 - d * d : 0) * .9)/' "$@"
neg "directions of the other side" strips.c 's/(j - i) \& 1 ? -1 : 1;/(j - i) \& 1 ? 1 : -1;/' "$@"
neg "planes' offset rounded down" strips.c 's/__builtin_ceil(l \* h \/ r + .01)/__builtin_floor(l * h \/ r)/' "$@"
neg "a batch's direction at another one" afs_plugin.py 's/face += bytes(o); far/face = bytes(o) + face; far/' "$@"
exit $rc
