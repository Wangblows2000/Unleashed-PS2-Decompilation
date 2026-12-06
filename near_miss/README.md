# Near misses (asm-to-C)

Best C drafts for functions that still use an ASM FALLBACK source. Not compiled by any build or test; the matched
asm source in `src/` stays authoritative until a draft matches. First line of each draft: `// near miss: equal/total
words, what still differs`. Re-check one with `python3 tools/session/cdiff.py near_miss/<file> ADDR SIZE [--module M]`
(size and module: `analysis/matches/<module>_0xADDR.json`), and try `tools/session/perm.py` for register/order diffs.
File names: `func_<ADDR>.cpp` (main ELF) or `<MODULE>_func_<ADDR>.cpp` (overlays).
