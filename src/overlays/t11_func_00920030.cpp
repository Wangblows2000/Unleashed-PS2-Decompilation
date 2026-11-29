#include "common.h"
struct Rec_00920030 { s32 active; s32 type; f32 dist; s32 pad; };
struct Grp_00920030 { Rec_00920030* recs; s32 n; };
struct O_00920030 {
    u8 pad0[0x173C];
    Grp_00920030* groups;
    u8 pad1740[0x1798 - 0x1740];
    s32 count;
    s32 idx;
    Grp_00920030* Cur() { s32 i = idx; return i < count ? &groups[i] : 0; }
};
extern "C" s32 func_00920030(O_00920030* self, s32 type, s32 range) {
    s32 best = -1;
    f32 bestv = (f32)1000000;
    if (self->Cur()) {
        s32 n = self->Cur()->n;
        Rec_00920030* r = self->Cur()->recs;
        for (s32 i = 0; i < n; i++, r++) {
            if (r->active) {
                f32 d = r->dist;
                if ((f32)range >= d && bestv > d) {
                    if (type < 0 || r->type == type) {
                        bestv = d;
                        best = i;
                    }
                }
            }
        }
    }
    return best;
}
