#!/bin/bash
# verify session evidence, hold failures, stage verified evidence+sources, rebuild reports
set -e
cd /home/claude/unleashed-ps2-decompilation
B=$(for g in 'family_w1[4-9]_*.json' 'family_w2[0-9]_*.json'; do python3 -I /home/claude/vtool/verify_fam.py "$g" 2>&1; done; python3 -I /home/claude/vtool/verify_single.py 2>&1)
echo "$B" | grep -E "^verified|^singles"
for f in $(echo "$B" | grep -oE "analysis/matches/[^']+\.json" | sort -u); do mv "$f" /home/claude/vtool/held/ 2>/dev/null || true; done
for f in $(echo "$B" | grep -oE "^\('[^']+\.json" | cut -c3-); do mv "analysis/matches/$f" /home/claude/vtool/held/ 2>/dev/null || true; done
python3 - <<'P' > /home/claude/vtool/stage.txt
import json,glob,subprocess,os
unt=set(subprocess.run(['git','ls-files','--others','--exclude-standard','--modified','analysis/matches','src'],capture_output=True,text=True).stdout.split())
out=set()
for p in glob.glob('analysis/matches/*.json'):
    if p not in unt: continue
    try: e=json.load(open(p))
    except ValueError: continue
    out.add(p)
    if 'results' in e:
        out.add(e['generated_source']); out.add(e.get('template') or '')
    else: out.add(e['inputs']['source'])
print('\n'.join(sorted(x for x in out if x and os.path.exists(x))))
P
python3 tools/scripts/build_inventory.py analysis/exports/functions_with_overlays.tsv | tail -2 | head -1
python3 tools/scripts/classify.py >/dev/null; python3 tools/scripts/progress.py | grep -E "Verified|In-scope matched|Unmatched"
