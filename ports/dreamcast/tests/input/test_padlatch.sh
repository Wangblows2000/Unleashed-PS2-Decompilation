#!/bin/sh
# Host check of the pad button latch src/platform/dc_padlatch.h. Negative controls must FAIL.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d build/test_padlatch.XXXXXX); trap 'rm -rf $T' EXIT
gcc -O1 -Wall -Wextra -Isrc/platform -o $T/t tests/input/test_padlatch.c && $T/t
neg() {
  mkdir -p $T/m; sed "$2" src/platform/dc_padlatch.h > $T/m/dc_padlatch.h
  if cmp -s src/platform/dc_padlatch.h $T/m/dc_padlatch.h; then echo "test_padlatch: control ($1) did not apply"; exit 1; fi
  gcc -O1 -w -I$T/m -o $T/n tests/input/test_padlatch.c
  if $T/n > /dev/null; then echo "test_padlatch: control ($1) passed: the test is blind"; exit 1; else echo "test_padlatch: control ($1) FAILs as required"; fi
}
neg "no latch" 's/l->moved |= diff/l->moved = diff/'
neg "read keeps movements" 's/l->moved &= .*/;/'
neg "read drops later movements" 's/l->moved &= .*/l->moved = 0;/'
neg "no age limit" 's/#define PL_AGE 30/#define PL_AGE 3000/'
neg "told not kept" 's/l->told = got;/;/'
neg "trigger without hysteresis" 's/#define PL_TRIG_OFF 0x30/#define PL_TRIG_OFF 0x40/'
neg "held trigger with pressure 0" 's/return v < PL_TRIG_ON ? 1 :/return v < PL_TRIG_ON ? 0 :/'
