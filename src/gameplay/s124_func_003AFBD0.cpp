#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
void* func_000E19A0(void* p);
int func_0010D330(void*);
void func_00217920(void* s, void* a);
void func_003A2060(void* a, void* b);
void func_003A99D0(void* a);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
extern u8 D_00874C40[]; extern u8 D_00890F80[];
extern u8 D_0087F7B0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_0087347C;
extern char D_007F0780[];
extern char D_007EFED8[];
extern char D_007F0098[];
extern char D_007F0090[];
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
class CMessage { public: int a, b, c; virtual ~CMessage() {} };
class Message_MsgPlayCSD : public CMessage { public: char* p; char* q; Message_MsgPlayCSD(char* x, char* y) { a = 0; p = x; q = y; } virtual ~Message_MsgPlayCSD() {} };
extern "C" void func_003AFBD0(char** self) {
    if (func_0010D330(D_0087F7B0)) {
        if (D_0087347C) {
            if (!D_00872CC0) {
                if (!D_00872C34) {
                    func_000E1670(D_00874C40);
                    func_00539F80(D_00874C40, (void*)func_000E16E0, D_00890F80);
                    D_00872C34 = 1;
                }
                D_00872CC0 = D_00874C40;
            }
            if (*(unsigned*)((char*)func_000E19A0(D_00872CC0) + 8) & 1) {
                char* s1 = *self;
                { CSDLIB_RCPtr_CSDLIB_CScene a(*(char**)(s1 + 0x50) + 0x854, D_007F0780, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                func_00217920(*(char**)(s1 + 0x50) + 0x854, D_007F0780);
                Message_MsgPlayCSD st(D_007F0098, D_007F0090);
                func_003A2060(*self, &st);
            }
        }
        func_003A99D0(self);
    }
}
