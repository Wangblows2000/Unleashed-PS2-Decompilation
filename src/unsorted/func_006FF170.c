/*
 * func_006FF170 -- SLUS_218.46, 0x006FF170, 32 bytes.
 * Status: MATCHED (byte-identical .text, no relocations) with mwccps2 3.0.x builds at -O3,p / -O4,p / -O4,s
 * (also 2.3.3/2.4 at -O3,p+). Exact compiler build and project flags are not yet pinned.
 * Names are placeholders: the original names of this function, struct and field are unknown.
 * Original source file unknown (the game is C++; C is used here because this body is C-compatible).
 */

typedef struct Unk28 {
    char pad[0x24];
    unsigned int unk24;
} Unk28; /* size 0x28: stride proven by the idx*40 address computation */

int func_006FF170(Unk28* arr, int idx) {
    return (arr[idx].unk24 & 4) != 0;
}
