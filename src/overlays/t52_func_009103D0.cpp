#include "common.h"
struct V3 { u8 raw[0xC]; };
struct Q4 { u8 raw[0x10]; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const V3* in);
    CVector_ENM_NIGH(f32 s) : x(s), y(s), z(s) {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_00517E30(CVector_ENM_NIGH* out, const V3* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const V3* in) { func_00517E30(this, in); }
struct Qt {
    f32 x, y, z, w;
    Qt(const Q4* in);
};
extern "C" void func_00516E40(Qt* out, const Q4* in);
inline Qt::Qt(const Q4* in) { func_00516E40(this, in); }
struct Mtx { f32 m[16]; };
struct Q2 { f32 x, y, z, w; };
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct Prm { u8 pad[0x34]; f32 f34; f32 f38; };
struct S {
    u8 pad0[0x4D0];
    u8 m4D0[0x10];
    u8 pad4E0[0x50];
    u8 m530[0x10];
    u8 pad540[0x45C];
    V3 v99C;
    Q4 q9A8;
    u8 pad9B8[0x1C];
    f32 f9D4;
    u8 pad9D8[0x4];
    s32 f9DC;
    u8 pad9E0[0x10];
    f32 f9F0;
    f32 f9F4;
    u8 pad9F8[0xC];
    s32 fA04;
    u8 padA08[0x64];
    s32 fA6C;
    s32 fA70;
    s32 fA74;
    u8 padA78[0x2AC];
    u8 mD24[0x10];
    u8 padD34[0x30];
    s32 fD64;
    u8 padD68[0x178];
    u8 mEE0[0x40];
    u8 padF20[0x90];
    s32 fFB0;
    s32 fFB4;
    s32 fFB8[2];
    s32 fFC0[2];
    u8 padFC8[0xA8];
    u8 m1070[0x10];
    u8 m1080[0x10];
    u8 m1090[0x10];
    u8 m10A0[0x10];
    s32 f10B0;
    f32 f10B4;
    s32 f10B8;
    u8 pad10BC[0x34];
    s32 f10F0;
    s32 f10F4;
    s32 f10F8;
    u8 pad10FC[0x4];
    u8 f1100;
    u8 pad1101[0x3];
    s32 f1104;
    s32 f1108;
    s32 f110C;
    s32 f1110[2];
    u8 m1118[0x4];
    u8 m111C[0x4];
    void* f1120;
    s32 f1124;
    f32 f1128;
    s32 f112C;
    f32 f1130;
    s32 f1134;
    s32 f1138;
    s32 f113C;
    s32 f1140;
    s32 f1144;
    s32 f1148;
    s32 f114C;
    s32 f1150;
    s32 f1154;
    s32 f1158;
    u8 pad115C[0x4];
    s32 f1160;
    s32 f1164;
    s32 f1168;
    u8 pad116C[0x10];
    s32 f117C;
    u8 pad1180[0x4];
    s32 f1184;
    u8 pad1188[0x4];
    s32 f118C;
    s32 f1190;
    s32 f1194;
    s32 f1198;
    u8 f119C;
};

extern "C" u8 D_00880F30[];
extern "C" u8 D_00880F90[];
extern "C" u8 D_007C2DD0[];
extern "C" u8 D_007C2DE0[];
extern "C" u8 D_007A7090[];
extern "C" Prm* func_002EEFB0();
extern "C" void func_0041BBA0(void* a, s32 b, s32 c, s32 d);
extern "C" void func_00278A30(void* self, f32 k);
extern "C" void func_001FA130(void* m, const CVector_ENM_NIGH& t, const Qt& r, const CVector_ENM_NIGH& s);
extern "C" void func_00278B20(void* self, V3* v);
extern "C" void func_00278B80(void* self, Q4* q);
extern "C" void func_00278B10(void* self, f32 x, f32 y, f32 z);
extern "C" Mtx func_001F8A30(void* p);
extern "C" CVector_ENM_NIGH func_008D0240(const Mtx& m, void* v);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" s32 func_00912690(void* self, void* p);
extern "C" Q2 func_001F8AC0(void* axis, s32 a);
extern "C" void func_00278BB0(void* self, const Q2& q);
extern "C" void func_00279180(void* self);
extern "C" void func_00912B60(void* self);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" It func_008F49E0(void* l, It a, It b);
extern "C" f32 func_00913460(void* self, f32 a, f32 b);
extern "C" void func_009103D0(S* self) {
    func_00278A30(self, self->fA04 == 0 ? func_002EEFB0()->f34 : func_002EEFB0()->f38);
    if (self->fA04 == 0) {
        func_0041BBA0(self->mD24, 0xC, self->f9DC, 0);
    } else {
        func_0041BBA0(self->mD24, 0xD, self->f9DC, 0);
    }
    {
        CVector_ENM_NIGH a(&self->v99C);
        func_001FA130(self->m4D0, a, Qt(&self->q9A8), CVector_ENM_NIGH(self->f9D4));
    }
    func_00278B20(self, &self->v99C);
    func_00278B80(self, &self->q9A8);
    func_008D0250(self->m1070, &func_008D0240(func_001F8A30(self->m530), D_00880F30));
    self->f1138 = func_00912690(self, self->m1070);
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->f1138));
    func_00278B10(self, self->f9D4, self->f9D4, self->f9D4);
    func_00279180(self);
    func_00912B60(self);
    func_001FA490(self->mEE0, D_007C2DE0);
    func_008D0250(self->m1080, D_007C2DD0);
    func_008D0250(self->m1090, D_007C2DD0);
    func_008D0250(self->m10A0, D_007A7090);
    self->f10B0 = 0;
    self->f10B4 = 1.0f;
    self->f10B8 = 0;
    self->f10F0 = 0;
    self->f10F4 = 0;
    self->f10F8 = 0;
    self->f1140 = 0;
    self->f113C = 0;
    self->f1144 = 0;
    self->f1148 = 0;
    self->f1160 = 0;
    self->f1150 = 1;
    self->f1164 = 0;
    self->f1168 = 1;
    self->f114C = 0;
    self->f1154 = 0;
    self->f1158 = 1;
    self->f117C = 0;
    self->f1184 = 0;
    self->f118C = 0;
    self->f1190 = 0;
    self->f1194 = 0;
    self->f1100 = 0;
    self->f1198 = 0;
    self->f119C = 0;
    self->fFB0 = 0;
    self->f1104 = 0;
    self->f1108 = 0;
    self->f110C = 0;
    for (u32 i = 0; i < 2; i++) self->f1110[i] = -1;
    func_008F49E0(self->m1118, It(self->f1120), It(self->m111C));
    self->f1124 = 0;
    self->f1128 = 0.5f;
    self->f1134 = 0;
    self->f112C = 0;
    self->f1130 = func_00913460(self, self->f9F0, self->f9F4);
    self->fFB4 = 0;
    self->fD64 = 0;
    for (int j = 0; j < 2; j++) {
        self->fFB8[j] = 0;
        self->fFC0[j] = 0;
    }
    self->fA6C = 0;
    self->fA70 = 0;
    self->fA74 = 0;
}
