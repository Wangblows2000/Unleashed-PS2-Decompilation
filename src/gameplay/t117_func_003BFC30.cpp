#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Mat;
extern "C" void func_001FA490(Mat*, const Mat*);
struct Mat {
    char b[0x40];
    Mat(const Mat& o) { func_001FA490(this, &o); }
    Mat& operator=(const Mat& o) { func_001FA490(this, &o); return *this; }
};
extern "C" Mat D_007C2DE0;
extern "C" double func_00688688(f32);
extern "C" int func_005395B0(double, double);
extern "C" void func_001F9F50(Mat*, s32);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_001FA0B0(Mat*, const C_0084A2C0*);
extern "C" Mat func_001FA500(void*, const Mat&);
class UnkVirt_003BFC30 {
public:
    char pad[0x1C];
    virtual void v0(); virtual f32 v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual s32 v25(s32, Mat*);
};
struct S {
    char pad0[0x170];
    s32 m170;
    char pad174[0x180 - 0x174];
    char m180[0x1C0 - 0x180];
    u32 m1C0;
    f32 m1C4;
    f32 m1C8;
    char pad1CC[0x1D0 - 0x1CC];
    s32 m1D0[16];
    f32 m210[16];
    f32 m250;
    s32 m254[16];
    f32 m294;
};
extern "C" void func_003BFC30(S* self, u32 idx) {
    char* e = (char*)((idx << 2) + (u32)self);
    s32* pa = (s32*)(e + 0x1D0);
    if (*pa != 0) return;
    s32* pb = (s32*)(e + 0x254);
    if (*pb != 0) return;
    f32* pt = (f32*)(e + 0x210);
    if (*pt <= 0.0f) {
        if (!(self->m250 <= 0.0f)) return;
        Mat m(D_007C2DE0);
        if (func_005395B0(func_00688688(self->m1C8), 0.0)) {
            func_001F9F50(&m, (s32)(182.04443359375f * ((360.0f / (f32)self->m1C0) * (f32)idx)));
            C_0084A2C0 v(0.0f, 0.0f, self->m294);
            func_001FA0B0(&m, &func_0016F6D0(v, (f32)(self->m1C0 - 1)));
        }
        m = func_001FA500(self->m180, m);
        *pa = ((UnkVirt_003BFC30*)self)->v25(self->m170, &m);
        *pb = 1;
        self->m250 = self->m1C8;
    } else {
        if (self->m1C4 < 0.0f) return;
        if (*pt < 0.0f) return;
        *pt -= ((UnkVirt_003BFC30*)self)->v1();
    }
}
