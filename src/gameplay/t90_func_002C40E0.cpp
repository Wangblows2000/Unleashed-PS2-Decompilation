#include "common.h"
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_002C40E0 { public: char p[8]; V8(0) V8(1) V8(2) virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28(s8, s32); };
struct O_002C40E0 {
    char p0[0x20]; s8 b20; char p21[0x68 - 0x21];
    s32 mode[8]; s32 cur[8]; s32 target[8]; s32 start[8]; s32 frames[8]; s32 left[8]; s32 step[8];
};
extern u8 D_0087C320[];
extern "C" s32 func_000E6890(void*);
extern "C" UnkVirt_002C40E0* func_002C3480(O_002C40E0*);
extern "C" s32 func_002C3340(s32);
extern "C" void func_002C40E0(O_002C40E0* s, s32 i, s32 target, s32 frames) {
    frames = frames * func_000E6890(D_0087C320) / 30;
    if (frames <= 0) frames = 1;
    s->target[i] = target;
    s->frames[i] = frames;
    s->left[i] = frames;
    f32 f = func_002C3480(s)->v28(s->b20, i);
    s->cur[i] = func_002C3340((s32)f);
    if (s->target[i] >= s->cur[i]) s->mode[i] = 4;
    else s->mode[i] = 5;
    s->start[i] = s->cur[i];
    s->step[i] = (s->target[i] - s->cur[i]) / frames;
    if (s->step[i] == 0) {
        if (s->mode[i] == 4) s->step[i] = 1;
        else s->step[i] = -1;
    }
}
