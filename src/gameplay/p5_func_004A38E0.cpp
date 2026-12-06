/*
 * func_004A38E0 -- SLUS_218.46, 0x004A38E0, 264 bytes. Names are placeholders.
 * Looks up an index with func_004A37E0 and returns a u16 field of the found 0x50-byte record as float, else 0.
 */
#include "common.h"
class CO_000F98C0_000D2760 { public: char pad[0xC]; CO_000F98C0_000D2760(int); ~CO_000F98C0_000D2760(); };
struct Rec_004A38E0 {
    char pad0[0xE];
    u16 val;
    char pad10[0x40];
};
struct Tab_004A38E0 {
    char pad0[4];
    Rec_004A38E0* recs;
};
struct Slot_004A38E0 {
    s32 state;
    char pad4[0x3C];
};
struct Self_004A38E0 {
    char pad0[0x264];
    Slot_004A38E0 rows[1][3];
};
extern "C" s32 func_004A37E0(void* self, s32 i, s32 j, const CO_000F98C0_000D2760& key);
extern "C" Tab_004A38E0* func_004A39F0(void* self, s32 i, s32 k);
extern "C" f32 func_004A38E0(Self_004A38E0* self, s32 i, s32 j, int key) {
    s32 r = func_004A37E0(self, i, j, CO_000F98C0_000D2760(key));
    if (r >= 0) {
        s32 k = j % 3;
        if (self->rows[i][k].state == 2) {
            return (f32)(u32)func_004A39F0(self, i, k)->recs[r].val;
        }
    }
    return 0.0f;
}
