#include "common.h"
struct Vv { char b[16]; };
extern "C" void func_000E5AD0(void*);
extern "C" void func_000D8FB0(void*);
extern "C" int func_000E77B0();
extern "C" void func_001EC880(int);
extern "C" void func_000D61D0(int);
extern "C" int func_000D6BD0(int);
extern "C" int SimpleViewerObject_Construct(int);
extern "C" int func_000DECC0();
extern char D_007A6CD8[];
extern "C" void func_0029DFE0(int, void*);
extern "C" void func_000D9180(void*);
extern "C" int func_000E59B0();
extern "C" int DisplayerListArray_Create(int);
extern "C" int func_000FC820();
extern "C" int func_000E5920();
extern "C" void func_000E5300(int);
extern "C" void func_000E52F0(int, int);
extern "C" void CVector_Construct3(Vv*, f32, f32, f32);
extern "C" void CVector_Destruct(Vv*, int);
extern "C" void func_001ECE10(int, int, Vv*);
extern f32 D_008708E0;
extern "C" void ModeSonicMotionViewer_vfunc00(int* p) {
    func_000E5AD0(p);
    func_000D8FB0(p);
    func_001EC880(func_000E77B0());
    func_000D61D0(1);
    int n = func_000D6BD0(0x2A0);
    if (n) n = SimpleViewerObject_Construct(n);
    p[3] = n;
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(p);
    p[7] = 0;
    DisplayerListArray_Create(func_000E59B0());
    p[1] = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    Vv v;
    CVector_Construct3(&v, 0.0f, D_008708E0, 0.0f);
    func_001ECE10(func_000E77B0(), 0x100000, &v);
    CVector_Destruct(&v, -1);
}
/* ModeSonicMotionViewer_vfunc00 was func_0025B650 (address 0x0025B650); evidence: analysis/naming/names.csv */
