#include "common.h"
struct Q4 { f32 x, y, z, w; };
struct V3 { f32 x, y, z; };
struct Bone { s32 id; Q4 q; f32 s; V3 p; };
struct Pose { Q4 q; Bone b[3]; s32 n; };
struct Map { char pad[8]; s8 idx[7]; s8 root; };
struct Anim {
    char pad0[0xA0]; Map* xA0; char padA4[0x48]; s32 xEC; char padF0[0x398]; Bone* x488;
    char pad48C[0x3E4]; char x870[0x3C]; char x8AC[0x18]; Pose pose;
};
extern "C" void func_003631C0(void*);
extern "C" s32 func_00363190(void*, void*, void*);
extern "C" Map* func_001106F0(Anim* self, void* a, Pose* out) {
    if (self->xEC == 0) {
        *out = self->pose;
        return 0;
    }
    func_003631C0(self->x870);
    self->xA0 = 0;
    if (!func_00363190(self->x870, a, self->x8AC)) {
        *out = self->pose;
    } else if (self->xA0) {
        out->n = self->pose.n;
        for (s32 i = 0; i < out->n; i++) {
            s8 k = self->xA0->idx[i];
            if (k != -1) {
                out->b[i] = self->x488[k];
            } else {
                out->b[i] = self->pose.b[i];
            }
        }
        s8 r = self->xA0->root;
        if (r != -1) {
            Bone* b = &self->x488[r];
            out->q.x = b->q.x;
            out->q.y = b->q.y;
            out->q.z = b->q.z;
            out->q.w = b->q.w;
        } else {
            out->q.x = self->pose.q.x;
            out->q.y = self->pose.q.y;
            out->q.z = self->pose.q.z;
            out->q.w = self->pose.q.w;
        }
    } else {
        *out = self->pose;
    }
    return self->xA0;
}
