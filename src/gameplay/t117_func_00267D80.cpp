#include "common.h"
struct P {
    char pad0[0x37C];
    u8 m37C;
    u8 m37D;
    u8 m37E;
    char pad37F[0x3DC - 0x37F];
    f32 m3DC;
    char pad3E0[0x424 - 0x3E0];
    s32 m424;
    char pad428[0x143C - 0x428];
    f32 m143C;
    f32 m1440;
};
struct S {
    char pad0[0x8];
    s32 m8;
    s32 mC;
    char pad10[0x4C - 0x10];
    u8 m4C;
    char pad4D[0x54 - 0x4D];
    u8 m54;
    char pad55[0x70 - 0x55];
    f32 m70;
    char pad74[0x78 - 0x74];
    f32 m78;
    char pad7C[0x140 - 0x7C];
    s32 m140;
    char pad144[0x148 - 0x144];
    s32 m148;
    char pad14C[0x1C0 - 0x14C];
    char m1C0[4];
};
extern "C" void func_00274A50(void*);
extern "C" void func_002676B0(S*, s32, P*);
extern "C" void func_0024C2E0(P*, s32);
extern "C" void func_002F1700(s32);
extern "C" s32 func_0024C400(P*);
extern "C" void func_0024C2C0(P*, f32);
extern "C" void func_0024BF30(P*, s32, s32);
extern "C" s32 func_00273F10(S*, P*);
extern "C" s32 func_002733A0(S*, P*);
extern "C" s32 func_00273890(S*, P*);
extern "C" s32 func_00273170(S*, P*);
extern "C" s32 func_00273300(S*, P*);
extern "C" s32 func_00272F40(S*, P*);
extern "C" s32 func_002728B0(S*, P*);
extern "C" s32 func_00272B20(S*, P*);
extern "C" s32 func_00273470(S*, P*, s32);
extern "C" s32 func_002735A0(S*, P*);
extern "C" s32 func_00273B50(S*, P*);
extern "C" s32 func_00273030(S*, P*);
extern "C" void func_00272930(S*, P*);
extern "C" void func_00267D80(S* s, P* p) {
    if (p->m37C) {
        s->m8 = 0;
        s->m4C = 0;
        s->m54 = 0;
        func_00274A50(s->m1C0);
    } else {
        if (++s->m8 > 5) func_002676B0(s, 3, p);
    }
    if (s->mC == 0) func_0024C2E0(p, 0);
    p->m37E = 0;
    s->m140 = 0;
    s->m148 = 0;
    if (s->m78 > 0.0f) {
        f32 v = s->m78 - p->m3DC;
        s->m78 = v;
        if (v <= 0.0f) {
            func_002F1700(p->m424);
            s->m78 = 0.0f;
        } else if (v < p->m1440 && func_0024C400(p)) {
            func_0024C2C0(p, (p->m143C - p->m1440) / 60.0f);
            func_0024BF30(p, 0, 0);
        }
    }
    if (!func_00273F10(s, p) && !func_002733A0(s, p) && !func_00273890(s, p) &&
        !func_00273170(s, p) && !func_00273300(s, p) && !func_00272F40(s, p) &&
        !func_002728B0(s, p) && !func_00272B20(s, p) && !func_00273470(s, p, 0) &&
        !func_002735A0(s, p) && !func_00273B50(s, p) && !func_00273030(s, p) &&
        s->m70 > 0.1f) {
        func_00272930(s, p);
    }
}
