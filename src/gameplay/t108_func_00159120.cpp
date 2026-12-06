#include "common.h"
extern "C" char D_007ACB30[];
extern "C" char D_007ACB38[];
extern "C" char D_007ACB50[];
extern "C" char D_007ACB70[];
extern "C" void func_00158F10();
extern "C" void func_00158F50();
extern "C" void func_00159040();
extern "C" void func_00159080();
extern "C" void func_001590E0();
extern "C" void* func_00159620(void*, char*);
extern "C" int func_00159680(void*, int, int, void*);
extern "C" void func_00159710(void*, int, int);
extern "C" void func_001597A0(void*);
extern "C" int func_0011B5A0(void*, void (*)(), void*);
extern "C" int sq_throwerror(void*, char*);
extern "C" int func_00116810(void*, void (*)(), void*, void*, void*);
extern "C" int sqstd_loadfile(void* a, void* path, void* c) {
    void* fp = func_00159620(path, D_007ACB30);
    void (*fn)() = func_00158F10;
    if (fp != 0) {
    u8 ch;
    u16 bom;
    if (func_00159680(&bom, 1, 2, fp) != 2) bom = 0;
    if (bom == 0xFAFA) {
        func_00159710(fp, 0, 2);
        if (func_0011B5A0(a, func_001590E0, fp) >= 0) {
            func_001597A0(fp);
            return 0;
        }
    } else {
        switch (bom) {
        case 0xFFFE:
            fn = func_00159080;
            break;
        case 0xFEFF:
            fn = func_00159040;
            break;
        case 0xBBEF:
            if (func_00159680(&ch, 1, 1, fp) == 0) {
                func_001597A0(fp);
                return sq_throwerror(a, D_007ACB38);
            }
            if (ch != 0xBF) {
                func_001597A0(fp);
                return sq_throwerror(a, D_007ACB50);
            }
            fn = func_00158F50;
            break;
        default:
            func_00159710(fp, 0, 2);
            break;
        }
        if (func_00116810(a, fn, fp, path, c) >= 0) {
            func_001597A0(fp);
            return 0;
        }
    }
    func_001597A0(fp);
    return -1;
    }
    return sq_throwerror(a, D_007ACB70);
}
/* sqstd_loadfile was func_00159120 (address 0x00159120); evidence: analysis/naming/names.csv */
