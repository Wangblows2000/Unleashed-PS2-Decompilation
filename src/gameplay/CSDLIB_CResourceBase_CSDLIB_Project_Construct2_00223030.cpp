#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* d);
extern "C" void func_002865A0(void* d, int f);
extern "C" void func_00286560(void* d, int f);
extern "C" void func_00221C20(void* d, void* a, void* b);
extern "C" void func_00221F90(void* d, void* a, void* b);
extern "C" void func_00221110(void* d);
extern "C" void func_002211D0(void* d);
extern "C" void func_00283E10(void* d);
extern "C" u8 D_008503B0[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00851F90[];
extern "C" u8 D_0084A120[];
class Vc { public: virtual void v0(); virtual void v1(void*); };
extern "C" char* CSDLIB_CResourceBase_CSDLIB_Project_Construct2(char* s, void* a) {
    int l0, l1, l2, l3;
    *(void**)s = D_008503B0;
    char* t = s + 4;
    CSDLIB_RCPtrAbs_Construct(t);
    *(void**)t = D_0084A130;
    func_002865A0(t, 0);
    func_00286560(t, 0);
    *(int*)(s + 0xC) = 0;
    *(void**)s = D_00851F90;
    func_00221C20(s + 0x10, &l0, &l1);
    func_00221F90(s + 0x20, &l2, &l3);
    t = s + 0x30;
    CSDLIB_RCPtrAbs_Construct(t);
    *(void**)t = D_0084A120;
    func_002865A0(t, 0);
    func_00221110(s + 0x3C);
    func_002211D0(s + 0x48);
    func_00283E10(s);
    ((Vc*)s)->v1(a);
    return s;
}
/* CSDLIB_CResourceBase_CSDLIB_Project_Construct2 was func_00223030 (address 0x00223030); evidence: analysis/naming/names.csv */
