#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void CMessageManager_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000FAF80(void*);
extern char D_00109D60[];
extern char D_00890C60[];
extern char D_00890C50[];
extern char D_0087C7C0[];
extern void* D_00872D88;
extern s8 D_00872D50;
extern s32 D_008733CC;
extern s8 D_008733C8;
extern s32 D_008733D0;
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); };
class CD_CMessageActor { public: char pad[0x28]; virtual ~CD_CMessageActor(); };
extern "C" void func_00109FD0(void*, CD_CMessageActor*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
inline void* inst() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, D_00109D60, D_00890C60);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
class CEntrance : public CD_TObject, public CD_CMessageActor {
public:
    u8 b4C;
    char pad4D[0x33];
    CVector m80;
    virtual ~CEntrance();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CEntrance::~CEntrance() {
    func_00109FD0(inst(), this);
    if (b4C) {
        if (D_008733CC > 0) {
            if (--D_008733CC == 0) {
                func_000FAF80(D_00890C50);
                D_008733C8 = 0;
            }
            b4C = 0;
        }
    }
    D_008733D0 = 0;
}
