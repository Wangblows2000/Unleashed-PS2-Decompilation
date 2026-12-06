#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
class CC_001FA0A0 { public: char b[0x40]; CC_001FA0A0(); };
struct Q { f32 x, y, z, w; };
extern "C" {
void func_00411AA0(void* p);
void func_003D80C0(void* p, f32 f);
void func_003D7DB0(void* p, s32 a, CC_001FA0A0* m, void* q);
void* func_001090D0(void* p, int n);
void func_002152F0(void* p, CC_001FA0A0* m);
CVector func_001F9D00(void* p);
CVector func_000DB420(CVector& a, const CVector& b);
Q func_001F8B90(CC_001FA0A0* m);
}
class CMessage { public: s32 f0; char pad4[8]; CMessage() : f0(0) {} virtual ~CMessage() {} };
class Message_MsgSetEvilCrankAction : public CMessage {
public:
    s32 f10;
    char pad14[0xC];
    CVector v20;
    CVector v30;
    Message_MsgSetEvilCrankAction(const CVector& p, const CVector& q, u8 k) : f10(k) { func_000DB420(v20, p); func_000DB420(v30, q); }
    virtual ~Message_MsgSetEvilCrankAction() {}
};
class UnkVirt_004117B0 { public: char pad[0x1C]; virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79(); virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89(); virtual void s90(); virtual void s91(); virtual void s92(); virtual void s93(); virtual void s94(); virtual void s95(); virtual void s96(); virtual void s97(); virtual void s98(); virtual void s99(); virtual void s100(); virtual void s101(); virtual void s102(); virtual void s103(); virtual void s104(); virtual void s105(); virtual void s106(); virtual void s107(); virtual void s108(); virtual void s109(); virtual void s110(); virtual void s111(); virtual void s112(); virtual void s113(); virtual void s114(); virtual void s115(); virtual void s116(); virtual void s117(); virtual void s118(); virtual void s119(); virtual void s120(); virtual void s121(); virtual void s122(); virtual void s123(); virtual void s124(); virtual void s125(); virtual void s126(); virtual void s127(); virtual void s128(); virtual void s129(); virtual void s130(); virtual void s131(); virtual void s132(); virtual void s133(); virtual void s134(); virtual void s135(); virtual void s136(); virtual void s137(); virtual void s138(); virtual void s139(); virtual void s140(); virtual void s141(); virtual void s142(); virtual void s143(); virtual void s144(); virtual void s145(); virtual void s146(); virtual void s147(); virtual void s148(); virtual void s149(); virtual void s150(); virtual void s151(Message_MsgSetEvilCrankAction* o); };
extern "C" UnkVirt_004117B0* func_001ED790(void* p, int a, int b);
extern void* D_00872F48;
extern "C" void func_004117B0(char* self) {
    func_00411AA0(self);
    func_003D80C0(self + 0x1F0, 2.0f);
    CC_001FA0A0 a;
    CC_001FA0A0 b;
    func_003D7DB0(self + 0x1B8, *(s32*)(self + 0x238), &a, self + 0xC0);
    func_002152F0(func_001090D0(self, 1), &a);
    func_003D7DB0(self + 0x1B8, *(s32*)(self + 0x23C), &b, self + 0xC0);
    if (*(u8*)(self + 0x21A)) {
        Message_MsgSetEvilCrankAction o(func_001F9D00(&b), func_001F9D00(self + 0xC0), *(u8*)(self + 0x219));
        func_001ED790(D_00872F48, 0, 0)->s151(&o);
    }
    func_003D7DB0(self + 0x1B8, *(s32*)(self + 0x240), &a, self + 0xC0);
    func_000DB420(*(CVector*)(self + 0x250), func_001F9D00(&a));
    *(Q*)(self + 0x270) = func_001F8B90(&a);
    func_003D7DB0(self + 0x1B8, *(s32*)(self + 0x244), &a, self + 0xC0);
    func_000DB420(*(CVector*)(self + 0x260), func_001F9D00(&a));
    *(Q*)(self + 0x280) = func_001F8B90(&a);
}
