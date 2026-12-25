# ee_ref: the EE as a reference (own R5900 + COP2 + VU0 micro interpreter on the ELF's words; `run.sh` lists the tests)
State 2026-12-24 (every number: random runs on the host, none in the game):
- Done: 13 natives of hw-hot (30,000 runs each, 0 differ but 630DD0 with tree scale 0, inf for Fmax, as x86 has it, and 58E2B0 with the box over its inputs); VU0 micro, 10 entries, 200,000 runs each, 0 differ since 88cd08069 (before it 5-25 % at entries 21, 134, 182); 5,849 FPU words, 0 differ but for exponent-255 inputs.
- `funcs` 300 runs each on hw-c18's translation: 36 functions, 0 differ (5B3F70: 93 valid runs, without its micro programs); `cop2`: 731 words, 0 differ.
- vf10 (68501597f): 26 of 29 functions give the same memory with other initial VF; 5AAB38, 5B0FF0, 5B1388 keep a leftover lane, as the original does.
- Open 1: `funcs` with the real micro programs in place (emu.c -DMICRO, the table of cop2_funcs.py). Open 2: whole functions with FPU compares (bc1 delay slots, bc1tl / bc1fl): only words and static facts are done; fp_select.py and fp_funcs.py are the unfinished start.
- Open 3: 5B3F70, 5B2E90, 5AFA40, 5AAB38 break off in many random runs (bad pointers): few valid ones.
