#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
extern "C" void func_000D6BF0(void* p);
struct M { u8 b0; u8 p[3]; s32 w4; };
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_0087FBC0[];
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class CSoundNodeInfo {
public:
    u8 pad0[8];
    s32 id;
    u32 flags;
    u8 pad10[0x10];
    CVector v;
    virtual ~CSoundNodeInfo();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CSoundNodeInfo::~CSoundNodeInfo() {
    s32 i = id;
    if (i != -1 && (flags & 1)) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                __register_global_object(D_00874A00, (void*)func_002C2570, D_0087FBC0);
                D_00872C2C = 1;
            }
            D_00873264 = (M*)D_00874A00;
        }
        M* m = D_00873264;
        if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, i, -1, -1);
    }
}
