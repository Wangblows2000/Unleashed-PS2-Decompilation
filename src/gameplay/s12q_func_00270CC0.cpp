#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { f32 v[16]; Q() {} };
struct St {
    char p0[8]; s32 w8; s32 wC; char p10[0x2C - 0x10]; s32 w2C; char p30[0x36 - 0x30]; u8 b36; char p37[0x41 - 0x37]; u8 b41;
    char p42[0x8C - 0x42]; s32 w8C; char p90[0x140 - 0x90]; f32 f140; f32 f144; f32 f148;
};
struct Pl {
    char p0[0x37E]; u8 b37E; char p37F; u8 b380; u8 b381; char p382[0x386 - 0x382]; u8 b386; char p387[0x38F - 0x387]; u8 b38F;
    char p390[0x3CC - 0x390]; s32 w3CC; char p3D0[0x3DC - 0x3D0]; f32 f3DC; char p3E0[0x3EC - 0x3E0]; s32 w3EC;
    char p3F0[0x424 - 0x3F0]; void* p424; char p428[0x460 - 0x428]; char o460[0x580 - 0x460]; s32 w580;
    char p584[0x5A0 - 0x584]; char o5A0[0x603 - 0x5A0]; u8 b603; u8 b604; char p605[0x860 - 0x605]; char o860[0x1368 - 0x860];
    f32 f1368; f32 f136C; char p1370[0x144C - 0x1370]; f32 f144C; char p1450[0x2658 - 0x1450]; s32 w2658;
};
extern "C" void func_0024BF30(Pl*, int, int);
extern "C" void func_00248930(Pl*, int);
extern "C" void func_0024ADA0(Pl*, int);
extern "C" void func_0024C2C0(Pl*, f32);
extern "C" Q func_001FA2C0(s32);
extern "C" C_0084A2C0 func_001DA790(Q*, void*);
extern "C" f32 func_001F96E0(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_001DA7A0(void*, C_0084A2C0*);
extern "C" void func_002485E0(Pl*, int, int);
extern "C" void func_002F8B60(f32);
extern "C" void func_0025FE00(void*, f32);
extern "C" int func_0024C300(Pl*);
extern "C" f32 func_002600C0(void*);
extern "C" int func_001EF220(Pl*);
extern "C" C_0084A2C0 func_000ED2F0(void*, int);
extern "C" void func_00248520(Pl*, C_0084A2C0*, f32);
extern "C" int func_0024C400(Pl*);
extern "C" C_0084A2C0 func_00248890(Pl*);
extern "C" C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
extern "C" void func_002676B0(St*, int, Pl*);
extern "C" void func_002F1700(void*);
extern "C" void func_002733A0(St*, Pl*);
extern "C" char D_00880F30[];
extern "C" void func_00270CC0(St* st, Pl* pl) {
    pl->b37E = 0;
    f32 scale = 1.0f;
    int mode = 0;
    if (st->wC > 0) {
        if (st->b41 == 1) {
            st->w8 = 4;
            func_0024BF30(pl, 0x47, 1);
            st->b41 = 0;
            func_00248930(pl, 0);
            pl->w580 = 0;
            pl->b604 = 1;
            if (!pl->b38F) func_0024ADA0(pl, 0x1C06A9);
            else func_0024ADA0(pl, 0x1D06A9);
        }
    }
    if (st->w8 == 0) {
        func_0024C2C0(pl, 0.033333335f);
        func_0024BF30(pl, 0x45, 0);
        mode = 1;
        pl->b380 = 1;
        st->w8 = 2;
        st->b41 = 0;
        pl->w580 = 0;
        pl->w2658 = 0;
    } else if (st->w8 == 2) {
        int an = 0x49;
        if (st->w2C) {
            mode = 3;
            Q a = func_001FA2C0(st->w8C);
            C_0084A2C0 b = func_001DA790(&a, D_00880F30);
            f32 d = func_001F96E0(pl->o460, &b);
            if (d >= 0.7f) an = 0x49;
            else if (d < -0.7f) an = 0x48;
            else {
                C_0084A2C0 c = func_001DA7A0(pl->o460, &b);
                if (c.y > 0.0f) an = 0x4A;
                else an = 0x4B;
            }
        } else {
            mode = 0;
        }
        pl->b380 = 1;
        pl->w580 = 0;
        if (st->w2C == 1 && !pl->b386) {
            st->w8 = 3;
            func_0024BF30(pl, an, 0);
            func_002485E0(pl, 2, 0);
            func_002F8B60(pl->f1368);
        } else {
            func_0024BF30(pl, 0x45, 0);
            func_0025FE00(pl->o860, pl->f144C);
        }
    } else if (st->w8 == 3) {
        pl->b380 = 1;
        mode = 4;
        if (func_0024C300(pl)) {
            st->w8 = 2;
            func_00248930(pl, 0);
            pl->b381 = 0;
        } else {
            if (func_002600C0(pl->o860) <= pl->f136C) pl->b381 = 1;
            else pl->b381 = 0;
        }
        scale = 2.0f;
        pl->w580 = 1;
    } else if (st->w8 == 4) {
        mode = 1;
        pl->b380 = 1;
        C_0084A2C0 t = func_000ED2F0(pl->o5A0, func_001EF220(pl));
        func_00248520(pl, &t, 0.7f);
        if (func_0024C300(pl)) st->w8 = 2;
        pl->w580 = 0;
    }
    switch (func_0024C400(pl)) {
    case 0x49: pl->b603 |= 1; break;
    case 0x48: pl->b603 |= 2; break;
    case 0x4B: pl->b603 |= 4; break;
    case 0x4A: pl->b603 |= 8; break;
    }
    if (mode == 1) {
        st->f140 *= 0.9f;
        st->f148 *= 0.9f;
    } else if (mode == 0) {
        st->f140 = 0.0f;
        st->f148 = 0.0f;
    } else if (mode == 3 || mode == 4) {
        C_0084A2C0 m = func_0016F6D0(&func_00248890(pl), 60.0f / pl->f3DC);
        Q r = func_001FA2C0(pl->w3CC);
        C_0084A2C0 s = func_001DA790(&r, &m);
        st->f140 = s.x;
        st->f148 = s.z;
        if (mode == 4) {
            st->f140 *= scale;
            st->f148 *= scale;
        }
    }
    if (!st->b36) {
        st->w8++;
        func_002676B0(st, 0, pl);
        func_0024BF30(pl, 0x46, 0);
        pl->b380 = 0;
        st->b41 = 0;
        pl->b381 = 0;
        func_00248930(pl, 0);
        pl->w3EC = 0;
    }
    func_002F1700(pl->p424);
    func_002733A0(st, pl);
}
