import re,subprocess
R='/home/claude/unleashed-ps2-decompilation'
o=subprocess.run(['python3','tools/scripts/progress.py'],cwd=R,capture_output=True,text=True).stdout
g=lambda pat: re.search(pat,o).groups()
tot,ex,no=g(r"Verified matches: (\d+) \(EXACT (\d+), NORMALIZED (\d+)\)")
cb,en,gp,lt,un=g(r"By kind: compiler-boilerplate (\d+), engine (\d+), gameplay (\d+), library-template (\d+), unknown (\d+)")
m,pc,mb,bp=g(r"In-scope matched: (\d+) \(([\d.]+) %\), bytes (\d+) \(([\d.]+) %\)")
f=lambda x:f"{int(x):,}"
p=R+'/README.md'; s=open(p).read()
s=re.sub(r"\*\*[\d.]+ % of in-scope functions matched\*\* — [\d,]+ of 24,611",f"**{pc} % of in-scope functions matched** — {f(m)} of 24,611",s)
s=re.sub(r"By size that is [\d.]+ % of in-scope code bytes \([\d,]+ of",f"By size that is {bp} % of in-scope code bytes ({f(mb)} of",s)
s=re.sub(r"\| Verified matches, all code \| .*\|",f"| Verified matches, all code | {f(tot)} (EXACT {f(ex)} · NORMALIZED {f(no)}) |",s)
s=re.sub(r"\| In scope \(game code \+ static initialisers\) \| .*\|",f"| In scope (game code + static initialisers) | {f(m)} / 24,611 functions ({pc} %) |",s)
s=re.sub(r"\| In-scope bytes \| .*\|",f"| In-scope bytes | {bp} % |",s)
s=re.sub(r"\| By kind \| .*\|",f"| By kind | compiler boilerplate {f(cb)} · gameplay {f(gp)} · unknown-owner leaf code {f(un)} · library templates {f(lt)} · engine {f(en)} |",s)
open(p,'w').write(s); print(m,pc,bp)
