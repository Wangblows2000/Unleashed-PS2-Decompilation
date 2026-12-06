#include "common.h"
struct L22 { char pad[0x10]; };
struct S22 { char pad[0x10]; };
class UnkVirt_00223130 { public: virtual ~UnkVirt_00223130(); };
extern "C" char D_007C5C20[];
extern "C" void func_000D1D70(void*);
extern "C" void func_000FDEA0(L22*, void*, const char*);
extern "C" u32 func_00223300(L22*);
extern "C" void* func_00223510(L22*, u32);
extern "C" char* func_00223460(void*);
extern "C" void* func_000FDAF0(void*, char*);
extern "C" s32 func_002233C0(void*);
extern "C" void func_00223330(S22*, void*, s32, s32);
extern "C" s32 func_00224EF0(void*, char*);
extern "C" void func_000D2760(S22*, s32);
extern "C" UnkVirt_00223130* func_00222F70(u32);
extern "C" UnkVirt_00223130* CSDLIB_CResourceBase_CSDLIB_Project_Construct(UnkVirt_00223130*);
extern "C" void* func_00223320(void*);
extern "C" void* func_000EA5C0(void*);
extern "C" s32 func_00283F40(UnkVirt_00223130*, void*, void*, s32);
extern "C" void func_00225060(void*, UnkVirt_00223130*, char*);
extern "C" void func_006584E0(s32);
extern "C" void func_000D1CA0();
extern "C" void func_000D2030(L22*, s32);
extern "C" void LoadNcpFilesFromArchive(void* self, void* arg) {
    func_000D1D70(arg);
    L22 lst;
    func_000FDEA0(&lst, arg, D_007C5C20);
    for (u32 i = 0; i < func_00223300(&lst); i++) {
        void* h = func_000FDAF0(arg, func_00223460(func_00223510(&lst, i)));
        void* e = func_00223510(&lst, i);
        S22 name;
        func_00223330(&name, e, 0, func_002233C0(func_00223510(&lst, i)) - 5);
        if (func_00224EF0(self, func_00223460(&name))) {
            func_000D2760(&name, -1);
            continue;
        }
        UnkVirt_00223130* p = func_00222F70(0x54);
        if (p) p = CSDLIB_CResourceBase_CSDLIB_Project_Construct(p);
        if (p) {
            void* u = func_00223320(h);
            bool ok = func_00283F40(p, u, func_000EA5C0(h), 0) != 0;
            if (ok) {
                func_00225060(self, p, func_00223460(&name));
            } else {
                delete p;
            }
        }
        func_000D2760(&name, -1);
    }
    func_006584E0(0);
    func_000D1CA0();
    func_000D2030(&lst, -1);
}
/* LoadNcpFilesFromArchive was func_00223130 (address 0x00223130); evidence: analysis/naming/names.csv */
