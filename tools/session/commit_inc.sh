#!/bin/bash
# usage: commit_inc.sh "message"
cd /home/claude/unleashed-ps2-decompilation
/home/claude/vtool/increment.sh 2>&1 | grep -v Broken | grep -v Traceback | grep -E "verified|In-scope"
python3 /home/claude/vtool/readme_update.py
xargs git add < /home/claude/vtool/stage.txt
git add analysis/functions analysis/reports README.md docs config tools 2>/dev/null
git add -u src 2>/dev/null
git commit -q -m "$1

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01CJyDhZcJNjvkFnSG9zMeS9" && git pull -q --rebase origin main && git push -q origin main 2>&1 | grep -v "moved\|location\|^remote: *$\|Unleashed-PS2"
git log --oneline -1
