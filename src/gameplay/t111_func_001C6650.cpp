#include "common.h"
struct S16 { u32 w0; char c[4]; u32 p; };
struct Mat;
extern "C" void func_001FA490(Mat* d, const Mat* s);
struct Mat { char b[0x40]; Mat(const Mat& o) { func_001FA490(this, &o); } };
struct Self { char pad[0x170]; void* f170; };
extern "C" {
extern char* D_00871008;
extern char* D_0087100C;
s32 func_001856C0(void*, s32);
void func_001856E0(void*, s32);
void func_001DCFD0(void*, void*);
s32 func_001DC880(void*, void*, void*);
s32 func_00184920(void*);
void func_001E5890(f32, void*);
void func_001C3E20(f32, Self*, s32, s32, s32);
s32 func_00186DB0(void*, s32);
void func_000DCC90(S16*, char*);
void func_0016B4F0(Self*, S16*);
void func_000D2760(S16*, s32);
void func_001DC8B0(void*, void*, void*, void*, Mat, void*, void*);
s32 func_001DD5C0(void*);
}
extern "C" void func_001C6650(Self* self, void* a, void* b, void* c, Mat m, void* d, void* e) {
    void* o = self->f170;
    if (func_001856C0(o, 0x13)) return;
    func_001DCFD0(o, d);
    if (func_001DC880(o, a, b) == 0) {
        if (!func_00184920(o) && func_001856C0(o, 0xE)) {
            void* o2 = self->f170;
            func_001E5890(1.0f, o2);
            if (!func_00184920(o2)) func_001C3E20(0.0f, self, 1, 1, 1);
            func_001856E0(o, 0xE);
        }
        if (func_00186DB0(o, 3)) {
            S16 t;
            func_000DCC90(&t, D_0087100C);
            func_0016B4F0(self, &t);
            func_000D2760(&t, -1);
        } else {
            S16 t;
            func_000DCC90(&t, D_00871008);
            func_0016B4F0(self, &t);
            func_000D2760(&t, -1);
        }
        func_001DC8B0(o, a, b, c, m, d, e);
    } else {
        if (func_001DD5C0(o) && func_00186DB0(o, 3)) {
            S16 t;
            func_000DCC90(&t, D_0087100C);
            func_0016B4F0(self, &t);
            func_000D2760(&t, -1);
        }
    }
}
