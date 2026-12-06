#include "common.h"
struct V2 { f32 x, y; };
class CD_00286430 { public: ~CD_00286430(); };
class CSDLIB_RCPtr_CSDLIB_CScene : public CD_00286430 { public: virtual ~CSDLIB_RCPtr_CSDLIB_CScene() {} s32 a; };
class CSDLIB_RCPtr_CSDLIB_CNode : public CD_00286430 { public: virtual ~CSDLIB_RCPtr_CSDLIB_CNode() {} s32 a; };
extern "C" void* D_00815F00[];
extern "C" char D_00816AC8[];
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_00218A10(void* s, void* d);
extern "C" void* func_002864C0(void* r);
extern "C" CSDLIB_RCPtr_CSDLIB_CNode func_00287870(void* v, void* d);
extern "C" V2 func_002825F0(void* v);
extern "C" void func_00514BE0(void* self, f32 x, f32 y, f32 w, f32 h, s32 n, f32 a, f32 b);
static inline void draw(char* self, V2 p) { func_00514BE0(self, p.x, p.y, 64.0f, 64.0f, *(s32*)(self + 0x150), *(f32*)(self + 0x148), *(f32*)(self + 0x144)); }
extern "C" void func_00514FD0(char* self) {
    if (*(s32*)(self + 0x14C) == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene obj = func_00218A10(self + 0x6B0, D_00815F00[0]);
        V2 p = func_002825F0(func_002864C0(&func_00287870(func_002864C0(&obj), D_00816AC8)));
        draw(self, p);
    }
}
