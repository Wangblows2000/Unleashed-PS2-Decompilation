#include "common.h"
extern "C" void func_001F94C0(void* v);
class C_00866548 { public: f32 x, y, z; C_00866548() { func_001F94C0(this); } virtual ~C_00866548() {} };
class CC_008DD340 { public: CC_008DD340(); virtual void v0(); s32 a; };
class CC_008DD360 { public: CC_008DD360(); char pad[8]; };
class C_00866A10 : public CC_008DD340 { public: C_00866A10() {} virtual void v0(); char pad[0x4]; };
class C_008669F0 : public CC_008DD340 { public: C_008669F0() {} virtual void v0(); char pad[0x14]; };
class C_008669D0 : public CC_008DD340 { public: C_008669D0() {} virtual void v0(); char pad[0x8]; C_00866548 v; };
class C_008669B0 : public CC_008DD340 { public: C_008669B0() {} virtual void v0(); };
class C_00866950 : public CC_008DD340 { public: C_00866950() {} virtual void v0(); };
class C_00866930 : public CC_008DD340 { public: C_00866930() {} virtual void v0(); char pad[0x4]; };
class C_00866990 : public CC_008DD340 { public: C_00866990() {} virtual void v0(); };
class C_00866970 : public CC_008DD340 { public: C_00866970() {} virtual void v0(); };
class C_00866910 : public CC_008DD340 { public: C_00866910() {} virtual void v0(); char pad[0xC]; };
class C_008668F0 : public CC_008DD340 { public: C_008668F0() {} virtual void v0(); char pad[0x8]; C_00866548 v; };
class C_008668D0 : public CC_008DD340 { public: C_008668D0() {} virtual void v0(); char pad[0x4]; };
class C_008668B0 : public CC_008DD340 { public: C_008668B0() {} virtual void v0(); };
class C_00866890 : public CC_008DD340 { public: C_00866890() {} virtual void v0(); };
class C_00866830 : public CC_008DD340 { public: C_00866830() {} virtual void v0(); char pad[0x8]; };
class C_00866850 : public CC_008DD340 { public: C_00866850() {} virtual void v0(); char pad[0x18]; };
class C_00866810 : public CC_008DD340 { public: C_00866810() {} virtual void v0(); char pad[0x4]; };
class C_008667F0 : public CC_008DD340 { public: C_008667F0() {} virtual void v0(); };
class C_008667D0 : public CC_008DD340 { public: C_008667D0() {} virtual void v0(); };
class C_008667B0 : public CC_008DD340 { public: C_008667B0() {} virtual void v0(); char pad[0x4]; };
class C_00866790 : public CC_008DD340 { public: C_00866790() {} virtual void v0(); char pad[0x8]; };
class C_00866870 : public CC_008DD340 { public: C_00866870() {} virtual void v0(); };
class X_008DCF40 : public CC_008DD360 {
public:
    X_008DCF40();
    C_00866A10 m8;
    C_008669F0 m14;
    C_008669D0 m30;
    C_008669B0 m50;
    C_00866950 m58;
    C_00866930 m60;
    C_00866990 m6C;
    C_00866970 m74;
    C_00866910 m7C;
    C_008668F0 m90;
    C_008668D0 mB0;
    C_008668B0 mBC;
    C_00866890 mC4;
    C_00866830 mCC;
    C_00866850 mDC;
    C_00866810 mFC;
    C_008667F0 m108;
    C_008667D0 m110;
    C_008667B0 m118;
    C_00866790 m124;
    C_00866870 m134;
    s32 f13C;
    s32 f140;
};
X_008DCF40::X_008DCF40() {
    f13C = 0x15;
    f140 = 0;
}
