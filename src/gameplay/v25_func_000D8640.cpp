#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual ~Base();
};
class CC_000F20E0 : public Base { public: char pad[0x4]; CC_000F20E0(); };
class CC_000E6990 : public Base { public: char pad[0xC]; CC_000E6990(); };
class CC_000E74A0 : public Base { public: char pad[0x7FC]; CC_000E74A0(); };
class CC_000E5740 : public Base { public: char pad[0x1C]; CC_000E5740(); };
class CC_004225A0 : public Base { public: char pad[0x1C]; CC_004225A0(); };
class CC_002158F0 : public Base { public: char pad[0x84]; CC_002158F0(); };
class CC_0040CF80 : public Base { public: char pad[0x50]; CC_0040CF80(); };
class CC_0040DDC0 : public Base { public: char pad[0x18]; CC_0040DDC0(); };
class CC_003C7AC0 : public Base { public: char pad[0xC]; CC_003C7AC0(); };
class CC_003FB800 : public Base { public: char pad[0x10]; CC_003FB800(); };
class CC_00450CE0 : public Base { public: char pad[0x4]; CC_00450CE0(); };
class CC_0044D520 : public Base { public: char pad[0x4]; CC_0044D520(); };
class CC_004ADFB0 : public Base { public: char pad[0x4]; CC_004ADFB0(); };
class CC_004AD1F0 : public Base { public: char pad[0x4]; CC_004AD1F0(); };
class CC_00330480 : public Base { public: char pad[0x4]; CC_00330480(); };
class CC_00456AD0 : public Base { public: char pad[0x108]; CC_00456AD0(); };
class CC_004C0600 : public Base { public: char pad[0x4]; CC_004C0600(); };
class CC_MAdventure : public Base { public: char pad[0x3C]; CC_MAdventure(); };
class CC_MWorld : public Base { public: char pad[0xC]; CC_MWorld(); };
class CC_MScenario : public Base { public: char pad[0x10]; CC_MScenario(); };
class CC_MCredit : public Base { public: char pad[0x1C]; CC_MCredit(); };
class CC_MSaveMain : public Base { public: char pad[0x80]; CC_MSaveMain(); };
class CC_MAutoSave : public Base { public: char pad[0x80]; CC_MAutoSave(); };
class CC_0025C7D0 : public Base { public: char pad[0x4]; CC_0025C7D0(); };
class CC_ModeSonicMotionViewer : public Base { public: char pad[0x5C]; CC_ModeSonicMotionViewer(); };
class CC_0027A090 : public Base { public: char pad[0x4]; CC_0027A090(); };
class CC_MChangeScreenModeSeq : public Base { public: char pad[0xC]; CC_MChangeScreenModeSeq(); };
class CC_MMCTest : public Base { public: char pad[0x28]; CC_MMCTest(); };
struct Inst { char pad[0x28]; s32 f28; char pad2C[4]; s32 f30; };
extern "C" s32 D_0087099C;
extern "C" s32 D_00870998;
extern "C" Base* D_00872CAC;
extern "C" Inst* D_00872C08;
extern "C" char D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_00878180[];
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void func_000D07D0();
extern "C" void func_000D6500(s32 i);
extern "C" void HeapStack_Push(s32 i);
extern "C" void HeapStack_Pop();
extern "C" void func_004CA950();
inline Inst* inst() {
    if (D_00872C08 == 0) {
        if (D_00872C04 == 0) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00878180);
            D_00872C04 = 1;
        }
        D_00872C08 = (Inst*)D_00874500;
    }
    return D_00872C08;
}
extern "C" void func_000D8640(s32 id) {
    D_00870998 = D_0087099C;
    if (D_00872CAC) {
        func_000D07D0();
        func_000D07D0();
        D_00872CAC->v2();
        if (D_00872CAC) {
            delete D_00872CAC;
            D_00872CAC = 0;
        }
        for (s32 i = 2; i < 12; i++) func_000D6500(i);
    }
    HeapStack_Push(1);
    switch (id) {
    case 1:
        D_0087099C = 1;
        D_00872CAC = new CC_000F20E0();
        break;
    case 3:
        D_0087099C = 3;
        D_00872CAC = new CC_000E6990();
        break;
    case 4:
        D_0087099C = 4;
        D_00872CAC = new CC_000E74A0();
        break;
    case 2:
        D_0087099C = 2;
        D_00872CAC = new CC_000E5740();
        break;
    case 22:
        D_0087099C = 22;
        D_00872CAC = new CC_004225A0();
        break;
    case 9:
        D_0087099C = 9;
        D_00872CAC = new CC_002158F0();
        break;
    case 10:
        D_0087099C = 10;
        D_00872CAC = new CC_0040CF80();
        break;
    case 11:
        D_0087099C = 11;
        D_00872CAC = new CC_0040DDC0();
        break;
    case 12:
        D_0087099C = 12;
        D_00872CAC = new CC_003C7AC0();
        break;
    case 13:
        D_0087099C = 13;
        D_00872CAC = new CC_003FB800();
        break;
    case 8:
        D_0087099C = 8;
        D_00872CAC = new CC_00450CE0();
        break;
    case 7:
        D_0087099C = 7;
        D_00872CAC = new CC_0044D520();
        break;
    case 23:
        D_0087099C = 23;
        D_00872CAC = new CC_004ADFB0();
        break;
    case 24:
        D_0087099C = 24;
        D_00872CAC = new CC_004AD1F0();
        break;
    case 25:
        D_0087099C = 25;
        D_00872CAC = new CC_00330480();
        break;
    case 26:
        D_0087099C = 26;
        D_00872CAC = new CC_00456AD0();
        break;
    case 27:
        D_0087099C = 27;
        D_00872CAC = new CC_004C0600();
        break;
    case 6:
        D_0087099C = 6;
        D_00872CAC = new CC_MAdventure();
        break;
    case 14:
        D_0087099C = 14;
        D_00872CAC = new CC_MWorld();
        break;
    case 15:
        D_0087099C = 15;
        D_00872CAC = new CC_MScenario();
        break;
    case 16:
        D_0087099C = 16;
        D_00872CAC = new CC_MCredit();
        break;
    case 17:
        D_0087099C = 17;
        D_00872CAC = new CC_MSaveMain();
        break;
    case 18:
        D_0087099C = 18;
        D_00872CAC = new CC_MAutoSave();
        break;
    case 19:
        D_0087099C = 19;
        D_00872CAC = new CC_MAutoSave();
        break;
    case 20:
        D_0087099C = 20;
        D_00872CAC = new CC_MAutoSave();
        break;
    case 5:
        D_0087099C = 5;
        D_00872CAC = new CC_0025C7D0();
        break;
    case 28:
        D_0087099C = 28;
        D_00872CAC = new CC_ModeSonicMotionViewer();
        break;
    case 30:
        D_0087099C = 30;
        D_00872CAC = new CC_0027A090();
        break;
    case 31:
        D_0087099C = 31;
        D_00872CAC = new CC_MChangeScreenModeSeq();
        break;
    case 32:
        D_0087099C = 32;
        D_00872CAC = new CC_MMCTest();
        break;
    }
    HeapStack_Pop();
    D_00872CAC->v0();
    func_004CA950();
    Inst* a = inst();
    a->f30 = inst()->f28;
    inst()->f28 = id;
}
