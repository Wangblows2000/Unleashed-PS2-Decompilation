#include "common.h"
class UnkVirt_00281F80 { public: virtual void v0(); virtual void v1(void* d); };
extern "C" u8 D_00851F60[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00851F50[];
extern "C" u8 D_00851F00[];
extern "C" u8 D_00851F10[];
extern "C" u8 D_00850370[];
extern "C" u8 D_00851F40[];
extern "C" u8 D_00851F30[];
extern "C" char D_007CB330[];
struct EC { EC() {} };
struct EA { EA() {} };
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, int);
extern "C" void func_00286560(void*, int);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void func_00109CA0(void*);
extern "C" void func_002835C0(void*, const EC&, const EA&);
extern "C" void func_002838C0(void*, const EC&, const EA&);
extern "C" char* func_0028DEF0(int, const char*, int);
extern "C" char* func_00280710(void*, char*, int*);
extern "C" f32 func_00287D80(void*);
struct T28C { void* vt; char m[8]; int c; };
extern "C" char* CSDLIB_CNode_Construct(char* self, int a1, void* a2, void* a3, int* a4, void* a5, void* a6) {
    *(void**)self = D_00851F60;
    char* in = self + 4;
    CSDLIB_RCPtrAbs_Construct(in);
    *(void**)in = D_0084A130;
    func_002865A0(in, 0);
    func_00286560(in, 0);
    *(int*)(self + 0xC) = 0;
    char* b = self + 0x10;
    *(void**)b = D_00851F50;
    func_00109CA0(b + 4);
    *(void**)self = D_00851F00;
    *(void**)(self + 0x10) = D_00851F10;
    func_002835C0(self + 0x20, EC(), EA());
    *(int*)(self + 0x30) = 0;
    *(int*)(self + 0x38) = 0;
    in = self + 0x44;
    CSDLIB_RCPtrAbs_Construct(in);
    *(void**)in = D_00850370;
    func_002865A0(in, 0);
    in = self + 0x4C;
    CSDLIB_RCPtrAbs_Construct(in);
    *(void**)in = D_00850370;
    func_002865A0(in, 0);
    func_002838C0(self + 0x54, EC(), EA());
    func_00286560(self + 4, 0);
    *(int*)(self + 0xC) = 0;
    CsdmRCPtr_Assign(self + 4, a2);
    *(int*)(self + 0xC) = a1;
    *(char**)(self + 0x64) = func_0028DEF0(0x30, D_007CB330, 0x34);
    *(char**)(self + 0x34) = func_00280710(a3, *(char**)(self + 0x64), a4);
    *(f32*)(*(char**)(self + 0x34) + 0x14) = func_00287D80(a5);
    *(char**)(*(char**)(self + 0x34) + 0x10) = self;
    *(int*)(self + 0x3C) = *a4;
    *(void**)(self + 0x40) = a5;
    if (a6) {
        T28C* p = (T28C*)(*(char**)(self + 0x64) + 0x20);
        if (p) {
            char* m = p->m;
            p->vt = D_00851F40;
            CSDLIB_RCPtrAbs_Construct(m);
            *(void**)m = D_0084A130;
            func_002865A0(m, 0);
            func_00286560(m, 0);
            p->c = 0;
            p->vt = D_00851F30;
            ((UnkVirt_00281F80*)p)->v1(a6);
        }
        *(T28C**)(self + 0x38) = p;
    }
    return self;
}
/* CSDLIB_CNode_Construct was func_00281F80 (address 0x00281F80); evidence: analysis/naming/names.csv */
