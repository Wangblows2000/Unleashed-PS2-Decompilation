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
class C_00850390 : public Bs {
public:
    C_00850390() { func_00286560(this, 0); }
    ~C_00850390() { CSDLIB_RCPtrAbs_Construct2(this, 0); }
    virtual void v0();
    char pad[0x4];
    bool operator!=(const C_00850390& o) const { void* x = func_00286520(&o); return func_00286520(this) != x; }
};
extern "C" C_00850390 func_00218A10(void* self, void* a);
extern "C" C_00850390 func_002843D0(void* p, void* a);
extern "C" void func_00218700(void** self, void* a, u32 n) {
    C_00850390 r = func_00218A10(self, a);
    if (r != C_00850390()) {
        C_00850390 t = func_002843D0(*self, a);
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
