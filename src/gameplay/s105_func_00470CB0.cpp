#include "common.h"
class UnkVirt_00470CB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32 a, f32 f, s32 b, s32 c);
    char pad2[0x569 - 0x20];
    u8 b569;
    char p3[0x56C-0x56A]; u8 b56c; char p4[0x5AC-0x56D]; s32 w5ac; char p5[0x64E-0x5B0]; u8 b64e; char p6[0x698-0x64F]; f32 f698;
};
struct Hold { char pad[0x5C]; f32 f5c; f32 f60; };
extern "C" UnkVirt_00470CB0* func_00164070(void);
extern "C" void func_00474BE0(void* p, s32 a);
extern "C" s32 D_007FD250[];
extern "C" f32 D_008701B8;
extern "C" void func_00470CB0(Hold* h) {
    UnkVirt_00470CB0* o = func_00164070();
    u8 v = o->b569;
    if (v >= 4 && v < 7) {
        o->v26(D_007FD250[0], o->f698, 1, 0);
    } else {
        o->v26(D_007FD250[0], D_008701B8, 1, 0);
    }
    if (o->b64e) h->f5c = 20.0f; else h->f5c = 0.0f;
    o->b64e = 0;
    o->b56c = 3;
    o->w5ac = 0;
    h->f60 = 4.0f;
    func_00474BE0(o, 1);
}
