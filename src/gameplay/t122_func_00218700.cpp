#include "common.h"
extern "C" {
void CSDLIB_RCPtrAbs_Construct(void* p);
void func_00286560(void* p, s32 a);
void* func_00286520(const void* p);
void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
void* func_002864C0(void* p);
void func_00287FE0(void* p, s32 a);
void func_00287FF0(void* p, s32 a);
}
struct Bs { Bs() { CSDLIB_RCPtrAbs_Construct(this); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene() { func_00286560(this, 0); }
    ~CSDLIB_RCPtr_CSDLIB_CScene() { CSDLIB_RCPtrAbs_Construct2(this, 0); }
    virtual void v0();
    char pad[0x4];
    bool operator!=(const CSDLIB_RCPtr_CSDLIB_CScene& o) const { void* x = func_00286520(&o); return func_00286520(this) != x; }
};
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_00218A10(void* self, void* a);
extern "C" CSDLIB_RCPtr_CSDLIB_CScene CsdmProject_GetSceneByKey(void* p, void* a);
extern "C" void func_00218700(void** self, void* a, u32 n) {
    CSDLIB_RCPtr_CSDLIB_CScene r = func_00218A10(self, a);
    if (r != CSDLIB_RCPtr_CSDLIB_CScene()) {
        CSDLIB_RCPtr_CSDLIB_CScene t = CsdmProject_GetSceneByKey(*self, a);
        if (func_00286520(&t)) {
            switch (n) {
            case 1:
                func_00287FE0(func_002864C0(&t), 0);
                func_00287FF0(func_002864C0(&t), 2);
                break;
            case 2:
                func_00287FE0(func_002864C0(&t), 3);
                func_00287FF0(func_002864C0(&t), 2);
                break;
            case 3:
                func_00287FE0(func_002864C0(&t), 1);
                func_00287FF0(func_002864C0(&t), 2);
                break;
            case 5:
                func_00287FE0(func_002864C0(&t), 2);
                func_00287FF0(func_002864C0(&t), 0);
                break;
            case 7:
                func_00287FE0(func_002864C0(&t), 2);
                func_00287FE0(func_002864C0(&t), 3);
                break;
            case 6:
                func_00287FE0(func_002864C0(&t), 2);
                func_00287FE0(func_002864C0(&t), 1);
                break;
            case 4:
                func_00287FE0(func_002864C0(&t), 2);
                func_00287FE0(func_002864C0(&t), 1);
                break;
            case 0:
                func_00287FE0(func_002864C0(&t), 1);
                break;
            }
        }
    }
}
