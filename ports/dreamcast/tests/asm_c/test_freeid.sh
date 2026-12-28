#!/bin/sh
# Host check of src/game/asm_c/free_id_00509850.cpp against the original's rule (src/*/s171_func_00509850.cpp, written out here).  sh tests/asm_c/test_freeid.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_freeid.XXXXXX); trap 'rm -rf $T' EXIT
cat > $T/t.cpp <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include "SRC"
static u32 ref(u32 s) {
    u32 id = 1;
    if (W(s + 0x14)) for (u32 n = W(s + 0x1C); n != s + 0x18;) if (id == W(n + 0x10)) { id++; n = W(s + 0x1C); } else n = W(n + 4);
    return id;
}
int main() {
    const u32 M = 0x20000000; if (mmap((void *)(uintptr_t)M, 1 << 20, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    int bad = 0; u32 top = 0;
    for (int t = 0; t < 20000; t++) {
        const u32 s = M, c = t % 50 == 0 ? 250 + rand() % 400 : rand() % 120, dense = rand() % 4; u32 prev = s + 0x18;
        W(s + 0x14) = c;
        u32 id[700]; for (u32 i = 0; i < c; i++) id[i] = dense ? i + 1 : (u32)(rand() % (2 * c + 1)) - (rand() % 8 == 0 ? 5 : 0);
        for (u32 i = c; i-- > 1;) { u32 j = rand() % (i + 1), x = id[i]; id[i] = id[j]; id[j] = x; }
        if (dense == 2 && c) id[rand() % c] = rand();
        for (u32 i = 0; i < c; i++) { const u32 n = M + 0x100 + 32 * i; W(n + 0x10) = id[i]; W(prev + 4) = n; prev = n; }
        W(prev + 4) = s + 0x18;
        const u32 a = ref(s), b = func_00509850(s); bad += a != b; if (a > top) top = a;
    }
    printf("test_freeid: 20000 lists, ids up to %u, %d differ\n", top, bad); return bad || top < 300;
}
C
sed -i "s|SRC|$PWD/src/game/asm_c/free_id_00509850.cpp|" $T/t.cpp
g++ -O1 -w -fno-pie -no-pie -o $T/t $T/t.cpp && $T/t
sed 's/u32 base = 1;/u32 base = 2;/' src/game/asm_c/free_id_00509850.cpp > $T/m.cpp; sed "s|$PWD/src/game/asm_c/free_id_00509850.cpp|$T/m.cpp|" $T/t.cpp > $T/x.cpp
g++ -O1 -w -fno-pie -no-pie -o $T/x $T/x.cpp; if $T/x > /dev/null; then echo "test_freeid: negative control passed"; exit 1; fi; echo "test_freeid: negative control FAILs as required"
