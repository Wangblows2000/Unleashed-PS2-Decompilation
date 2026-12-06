#include "common.h"
class CC_003206F0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); char pad[8]; CC_003206F0(); };
class CC_CMessageActor { public: char pad[0x28]; virtual void w0(); CC_CMessageActor(); };
struct CC_000E57E0 { char b[8]; CC_000E57E0(); };
struct CC_000FD090 { char b[4]; CC_000FD090(); };
struct CC_000E57D0 { s32 v; CC_000E57D0(s32); };
class MAutoSave;
extern "C" MAutoSave* D_00873820;
extern "C" s32 D_00872C0C;
extern "C" void* func_002159C0();
extern "C" void func_00109ED0(void*, CC_CMessageActor*);
extern "C" void func_000E57C0(CC_000E57E0*, const CC_000E57D0&);
extern "C" void* func_000E65B0(void*);
extern "C" s32 func_002C0660(void*, s32);
extern "C" void func_00215B80(s32);
extern "C" void func_000E1FE0(s32);
class MAutoSave : public CC_003206F0, public CC_CMessageActor {
public:
    s32 f38, f3C, f40, f44;
    CC_000E57E0 m48;
    s32 f50;
    CC_000FD090 m54;
    MAutoSave();
};
MAutoSave::MAutoSave() : f38(0), f3C(0), f50(0) {
    func_00109ED0(func_002159C0(), this);
    if (!D_00873820) D_00873820 = this;
    f44 = 0;
    f40 = 0;
    func_000E57C0(&m48, CC_000E57D0(0));
    s32 b = func_002C0660(func_000E65B0(&D_00872C0C), 30) == 0x12;
    if (b) {
        func_00215B80(0);
        func_000E1FE0(2);
    }
}
