#include "common.h"
extern "C" char D_007F0760[];
extern "C" void func_002178B0(void* a, void* b);
extern "C" int func_00217A50(void* a, void* b);
extern "C" int func_002173B0(void* a, void* b);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287F60(void* p, void* c);
struct CD_00286430 { virtual ~CD_00286430(); unsigned unk4; };
struct CSDLIB_RCPtr_CSDLIB_CScene : CD_00286430 { ~CSDLIB_RCPtr_CSDLIB_CScene() {} };
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_00218A10(void* s, void* a);
struct Glb { char pad[0x34]; int f34; };
extern Glb* D_00872F48;
extern "C" void func_003B6A00(char* self) {
    if (D_00872F48->f34 && *(int*)(self + 0x12CC) != 1) func_002178B0(self + 0x1C4, D_007F0760);
    {
        if (!func_00217A50(self + 0x1C4, D_007F0760)) {
            switch (*(int*)(self + 0x12CC)) {
            case 0: {
                if (*(int*)(self + 0x12D0) < *(int*)(self + 0x12D4)) {
                    int c = ((*(int*)(self + 0x12D0) << 8) - *(int*)(self + 0x12D0)) / *(int*)(self + 0x12D4) | -0x100;
                    { CSDLIB_RCPtr_CSDLIB_CScene o = func_00218A10(self + 0x1C4, D_007F0760);
                    func_00287F60(func_002864C0(&o), &c); }
                    (*(int*)(self + 0x12D0))++;
                }
                break; }
            case 1: {
                if (*(int*)(self + 0x12D0) < *(int*)(self + 0x12D4)) {
                    int c = ((*(int*)(self + 0x12D0) - (*(int*)(self + 0x12D0) << 8)) / *(int*)(self + 0x12D4) + 255) | -0x100;
                    { CSDLIB_RCPtr_CSDLIB_CScene o = func_00218A10(self + 0x1C4, D_007F0760);
                    func_00287F60(func_002864C0(&o), &c); }
                    (*(int*)(self + 0x12D0))++;
                } else func_002178B0(self + 0x1C4, D_007F0760);
            break; }
            case 2: {
                if (func_002173B0(self + 0x1C4, D_007F0760)) func_002178B0(self + 0x1C4, D_007F0760);
            break; }
            }
        }
    }
}
