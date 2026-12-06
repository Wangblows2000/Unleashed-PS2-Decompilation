#include "common.h"
extern "C" char D_007EFF78[];
extern "C" char D_007EFED0[];
extern "C" char D_007F0370[];
extern "C" char D_007F0360[];
extern "C" char D_007F0368[];
extern "C" char D_007F0358[];
extern "C" void* D_00872F48;
class CMessage { public: int w; char pad[8]; virtual ~CMessage() {} };
class Message_MsgPlayCSD : public CMessage { public: void* p; void* q; Message_MsgPlayCSD(void* a, void* b) { w = 0; p = a; q = b; } virtual ~Message_MsgPlayCSD() {} };
class Message_MsgSSoIsAtkData : public CMessage { public: u8 b0; u8 b1; Message_MsgSSoIsAtkData() { w = 0; } virtual ~Message_MsgSSoIsAtkData() {} };
class UnkVirt_003A59E0 { public: char pad[0x1C]; virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67(); virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71(); virtual void s72(); virtual void s73(); virtual void s74(); virtual void s75(); virtual void s76(); virtual void s77(); virtual void s78(); virtual void s79(); virtual void s80(); virtual void s81(); virtual void s82(); virtual void s83(); virtual void s84(); virtual void s85(); virtual void s86(); virtual void s87(); virtual void s88(); virtual void s89(); virtual void s90(); virtual void s91(); virtual void s92(); virtual void s93(); virtual void s94(); virtual void s95(); virtual void s96(); virtual void s97(); virtual void s98(); virtual void s99(); virtual void s100(); virtual void s101(); virtual void s102(); virtual void s103(); virtual void s104(); virtual void s105(); virtual void s106(); virtual void s107(); virtual void s108(); virtual void s109(); virtual void s110(); virtual void s111(); virtual void s112(); virtual void s113(); virtual void s114(); virtual void s115(); virtual void s116(); virtual void s117(); virtual void s118(); virtual void s119(); virtual void s120(); virtual void s121(); virtual void s122(); virtual void s123(); virtual void s124(); virtual void s125(); virtual void s126(); virtual void s127(); virtual void s128(); virtual void s129(); virtual void s130(); virtual void s131(); virtual void s132(); virtual void s133(); virtual void s134(); virtual void s135(); virtual void s136(); virtual void s137(); virtual void s138(); virtual void s139(); virtual void s140(); virtual void s141(); virtual void s142(); virtual void s143(); virtual void s144(); virtual void s145(); virtual void s146(); virtual void s147(); virtual void s148(); virtual void s149(); virtual void s150(); virtual void s151(); virtual void s152(); virtual void s153(); virtual void s154(); virtual void s155(void* a); };
extern "C" UnkVirt_003A59E0* func_001ED790(void* a, int b, int c);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_003A2060(void* a, void* b);
extern "C" void CockpitHud_UpdateQteButton(char* self) {
    UnkVirt_003A59E0* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        Message_MsgSSoIsAtkData x;
        o->s155(&x);
        if (x.b1 && !x.b0 && func_00217440(*(char**)(self + 0x87C), D_007EFF78, D_007EFED0)) {
            if (func_00217440(*(char**)(self + 0x87C), D_007F0370, D_007EFED0)) {
                Message_MsgPlayCSD a(D_007F0360, D_007F0368);
                func_003A2060(*(void**)self, &a);
            }
        } else if (!func_00217440(*(char**)(self + 0x87C), D_007F0370, D_007EFED0)) {
            Message_MsgPlayCSD b(D_007F0360, D_007F0358);
            func_003A2060(*(void**)self, &b);
        }
    }
}
/* CockpitHud_UpdateQteButton was func_003A59E0 (address 0x003A59E0); evidence: analysis/naming/names.csv */
