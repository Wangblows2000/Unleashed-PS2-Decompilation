#include "common.h"
struct W;
struct S { u32 unk0; u32 unk4; char* unk8; };
struct Q_B { u8 unk0[0x1C]; };
struct Q : Q_B {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 d);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35();
    virtual s32 v36(s32 a);
    u8 pad[0x994 - 0x20]; W* unk994; u8 pad2[0xA60 - 0x998]; u8 unkA60[0xE0]; u8 unkB40[16]; u8 pad3[0x11AC - 0xB50]; s32 unk11AC;
};
struct O { u8 unk0[0x5C]; W* unk5C; };
extern "C" Q* func_00164070();
extern "C" S* func_00164120(void*);
extern "C" void func_006819D8(void*, const char*);
extern "C" void func_00447B60(W*);
extern "C" void BossEggLancer_CStateFootWorkTV_vfunc04_LANCER(O* s) {
    Q* q = func_00164070();
    s->unk5C = q->unk994;
    if (!q->v36(0xC)) q->v26(0xC, 1, 0, 0.2f);
    q->unk11AC = 1;
    S* r = func_00164120(q->unkA60);
    func_006819D8(q->unkB40, (r->unk0 & 1) ? r->unk8 : (char*)r + 1);
    func_00447B60(s->unk5C);
}
