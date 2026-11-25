#!/usr/bin/env bash
# Reproducible Ghidra + Emotion Engine Reloaded setup for Linux x86-64.
#
# Builds Ghidra from source because the sandbox this project started in could not
# download GitHub release assets. On a normal machine you may instead download the
# official Ghidra 12.2 release and the matching EER release zip and skip to step 5.
#
# Pinned versions (see docs/TOOLCHAIN.md):
#   OpenJDK 25.0.5.1 (conda-forge openjdk-25.0.5.1-h1602c4f_2)
#   Gradle 9.3.1     (conda-forge gradle-9.3.1-h707e725_0)
#   Ghidra tag Ghidra_12.2_build (8ca9077040cc43cd790babcfccf19475622a3e9a)
#   EER commit 4c787f8adcfa426031bd892c76ffc68368d3894e (CHANGELOG v2.1.39, "support for Ghidra 12.2")
#
# Usage: tools/scripts/setup_ghidra.sh [TOOLS_DIR]   (default: tools/local, git-ignored)
set -euo pipefail

REPO="$(cd "$(dirname "$0")/../.." && pwd)"
T="${1:-$REPO/tools/local}"
mkdir -p "$T/dl"
GHIDRA_TAG=Ghidra_12.2_build
EER_COMMIT=4c787f8adcfa426031bd892c76ffc68368d3894e

# 1. JDK 25 + Gradle 9.3.1 from conda-forge (.conda = zip of zstd tarballs).
python3 -m pip install -q --break-system-packages zstandard >/dev/null 2>&1 || python3 -m pip install -q zstandard
cd "$T/dl"
[ -f openjdk.conda ] || curl -fsSL -o openjdk.conda https://conda.anaconda.org/conda-forge/linux-64/openjdk-25.0.5.1-h1602c4f_2.conda
[ -f gradle.conda ]  || curl -fsSL -o gradle.conda  https://conda.anaconda.org/conda-forge/noarch/gradle-9.3.1-h707e725_0.conda
python3 - "$T" <<'PY'
import sys, zipfile, tarfile, zstandard, os
t = sys.argv[1]
for pkg, dst in (("openjdk.conda", "jdk25"), ("gradle.conda", "gradle9")):
    out = os.path.join(t, dst)
    if os.path.isdir(out):
        continue
    z = zipfile.ZipFile(pkg)
    for n in z.namelist():
        if n.startswith("pkg-") and n.endswith(".tar.zst"):
            tarfile.open(fileobj=zstandard.ZstdDecompressor().stream_reader(z.open(n)), mode="r|").extractall(out)
PY
export JAVA_HOME="$T/jdk25/lib/jvm"
export PATH="$T/gradle9/share/gradle-9.3.1/bin:$JAVA_HOME/bin:$PATH"
java -version

# 2. Ghidra source at the release tag.
if [ ! -d "$T/ghidra-src/.git" ]; then
  GIT_LFS_SKIP_SMUDGE=1 git clone --depth 1 --branch "$GHIDRA_TAG" https://github.com/NationalSecurityAgency/ghidra "$T/ghidra-src"
fi
cd "$T/ghidra-src"

# 3. Third-party dependencies. github.com/.../raw/ is rewritten to raw.githubusercontent.com,
#    then the official script runs to verify hashes and unpack.
if [ ! -d dependencies/flatRepo ]; then
  gradle -q -I gradle/support/fetchDependencies.gradle -Doffline -DnoEclipse init > /tmp/ghidra_deps_plan.sh 2>/dev/null || true
  grep '^curl ' /tmp/ghidra_deps_plan.sh \
    | sed -E "s#https://github.com/NationalSecurityAgency/ghidra-data/raw/#https://raw.githubusercontent.com/NationalSecurityAgency/ghidra-data/#; s#^curl -L #curl -fsSL -m 600 #" \
    > /tmp/ghidra_deps_curl.sh
  mkdir -p dependencies/downloads
  bash /tmp/ghidra_deps_curl.sh || true
  gradle -q -I gradle/support/fetchDependencies.gradle -DnoEclipse -DhideDownloadProgress init || true
fi

# 4. Build the distribution (Maven Central mirror avoids HTTP 429s seen in CI-like sandboxes).
#    In session 1 the SBOM part of :assembleDistribution failed ("Cannot expand ZIP ...jgrapht-core...")
#    after the dist tree was assembled; the SBOM is not needed, so copy the platform natives by hand.
if [ ! -d build/dist/ghidra_12.2_DEV ] && ! ls build/dist/ghidra_12.2_*linux_x86_64.zip >/dev/null 2>&1; then
  gradle -I "$REPO/tools/build/gradle-mirror-init.gradle" --no-daemon buildGhidra || true
fi
if ls build/dist/ghidra_12.2_*linux_x86_64.zip >/dev/null 2>&1; then
  cd "$T"; [ -d ghidra ] || { unzip -q "$(ls "$T"/ghidra-src/build/dist/ghidra_12.2_*linux_x86_64.zip | head -1)" -d ghidra-unz \
    && mv ghidra-unz/ghidra_* ghidra && rmdir ghidra-unz; }
else
  for src in $(find Ghidra GPL -type d -path "*/build/os/linux_x86_64"); do
    mod=${src%/build/os/linux_x86_64}
    mkdir -p "build/dist/ghidra_12.2_DEV/$mod/os/linux_x86_64"
    cp -a "$src"/* "build/dist/ghidra_12.2_DEV/$mod/os/linux_x86_64/"
  done
  test -x build/dist/ghidra_12.2_DEV/Ghidra/Features/Decompiler/os/linux_x86_64/decompile
  cd "$T"; ln -sfn "$T/ghidra-src/build/dist/ghidra_12.2_DEV" ghidra
fi
export GHIDRA_INSTALL_DIR="$T/ghidra"

# 5. Emotion Engine Reloaded extension, built against that install.
if [ ! -d "$T/eer/.git" ]; then
  git clone https://github.com/chaoticgd/ghidra-emotionengine-reloaded "$T/eer"
  git -C "$T/eer" checkout "$EER_COMMIT"
fi
cd "$T/eer"
gradle -I "$REPO/tools/build/gradle-mirror-init.gradle" --no-daemon -PGHIDRA_INSTALL_DIR="$GHIDRA_INSTALL_DIR" buildExtension
rm -rf "$GHIDRA_INSTALL_DIR/Ghidra/Extensions/ghidra-emotionengine-reloaded"
rm -rf "$GHIDRA_INSTALL_DIR/Ghidra/Extensions/eer"
unzip -q -o "$(ls dist/*.zip | head -1)" -d "$GHIDRA_INSTALL_DIR/Ghidra/Extensions/"
# The extension zip ships r5900.slaspec without a compiled .sla; compile it once.
"$GHIDRA_INSTALL_DIR/support/sleigh" -a "$GHIDRA_INSTALL_DIR/Ghidra/Extensions/eer/data/languages"
test -f "$GHIDRA_INSTALL_DIR/Ghidra/Extensions/eer/data/languages/r5900.sla"

echo "Ghidra: $GHIDRA_INSTALL_DIR"
echo "export JAVA_HOME=$JAVA_HOME GHIDRA_INSTALL_DIR=$GHIDRA_INSTALL_DIR"
