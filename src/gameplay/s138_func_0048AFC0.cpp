#include "common.h"
struct V3 { f32 x, y, z; };
struct M { u32 w[16]; };
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" void func_001FA500(void* r, void* a, void* b);
extern "C" CVector func_001F9D00(void* m);
extern "C" void func_002C5D30(int a, V3* pos, int b, int c, f32 f);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_0048AFC0(char* self) {
    V3 posA;
    V3 posB;
    if (*(int*)(self + 0x458) != -1) {
        if (*(int*)(self + 0x47C)) {
            if (*(int*)(self + 0x468)) {
                M m;
                func_001FA500(&m, self + 0x360, self + 0x3A0);
                { CVector v = func_001F9D00(&m); posA.x = v.x; posA.y = v.y; posA.z = v.z; }
                func_002C5D30(*(int*)(self + 0x458), &posA, 0, 0, 120.0f);
            } else {
                func_002C5C30(*(int*)(self + 0x458), 0, 0, 0);
            }
        }
    }
    if (*(int*)(self + 0x45C) != -1) {
        if (*(int*)(self + 0x47C)) {
            if (*(int*)(self + 0x46C)) {
                M m;
                func_001FA500(&m, self + 0x360, self + 0x3A0);
                { CVector v = func_001F9D00(&m); posB.x = v.x; posB.y = v.y; posB.z = v.z; }
                func_002C5D30(*(int*)(self + 0x45C), &posB, 0, 0, 120.0f);
            } else {
                func_002C5C30(*(int*)(self + 0x45C), 0, 0, 0);
            }
        }
    }
}
