#include "common.h"
struct CO_00996930_009968C0 {
    char pad[0x10];
    CO_00996930_009968C0(void* s);
    ~CO_00996930_009968C0();
};
class UnkVirt_009890A0 {
public:
    u8 p0[0x1C];
    virtual void v0();
    virtual f32 v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
    virtual void v27();
    virtual s32 v28();
    u8 p20[0xA04 - 0x20]; s32 uA04; f32 uA08; f32 uA0C; s32 uA10;
    u8 p1[0xA60 - 0xA14]; u8 uA60[4];
};
extern "C" const char* D_0099D108[];
extern "C" const char* D_0099D130[];
extern "C" void* func_00164120(void*);
extern "C" s32 func_00996600(CO_00996930_009968C0*, const char*);
extern "C" void func_00987A70(UnkVirt_009890A0*, s32);
extern "C" void func_009890A0(UnkVirt_009890A0* s) {
    CO_00996930_009968C0 str(func_00164120(s->uA60));
    if (func_00996600(&str, D_0099D108[0]) == 0 || func_00996600(&str, D_0099D130[0]) == 0) return;
    switch (s->uA04) {
    case 0:
        if (s->uA08 >= 0.0f) {
            s->uA08 -= s->v1();
            if (s->uA08 < 0.0f) {
                if (s->uA10) s->v26(0xB, 0, 0, 0.2f);
                else s->uA04 = 1;
                func_00987A70(s, 2);
            }
        } else {
            if (s->v28()) {
                s->v26(0xA, 0, 0, 0.2f);
                s->uA04 = 1;
            }
        }
        break;
    case 1:
        if (s->uA0C >= 0.0f) {
            s->uA0C -= s->v1();
            if (s->uA0C < 0.0f) {
                if (s->uA10) s->v26(9, 0, 0, 0.2f);
                else s->uA04 = 2;
                func_00987A70(s, 0);
            }
        } else {
            if (s->v28()) {
                s->v26(0xC, 0, 0, 0.2f);
                s->uA04 = 2;
            }
        }
        break;
    }
}
