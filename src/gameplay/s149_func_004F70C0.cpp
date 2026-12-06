#include "common.h"
extern "C" char* func_006819D8(char*, const char*);
extern "C" char* func_006815D0(char*, const char*);
extern "C" void func_006835C8(char*);
extern "C" char* func_00681700(char*, int);
extern "C" int func_0065DDB8(int, char*, int);
extern "C" int func_0065D770(char*, int);
extern "C" int func_0065DB78(int, int, int);
extern "C" void func_0065DA00(int);
extern "C" void func_0027F610(const char*, const char*);
extern "C" char D_00815208[];
extern "C" char D_00815300[];
extern "C" char D_00768580[];
extern "C" int D_008739D8;
extern "C" int CSDLIB_CReadFileDefaultPS2_vfunc01(int self, char* buf, char* name) {
    char b2[256];
    char b1[256];
    if (D_008739D8) {
        func_006819D8(b1, name);
        func_006815D0(b1, D_00815208);
        func_006835C8(b1);
        char* p;
        for (;;) { p = func_00681700(b1, '/'); bool nf = !p; if (nf) break; *p = '\\'; }
        func_006819D8(b2, D_00768580);
        func_006815D0(b2, b1);
    } else {
        func_006819D8(b2, D_00768580);
        func_006815D0(b2, name);
    }
    int h = func_0065D770(b2, 1);
    if (h < 0) { func_0027F610(D_00815300, name); return 0; }
    int r = func_0065DB78(h, 0, 2);
    func_0065DB78(h, 0, 0);
    if (r < 0) { func_0065DA00(h); return 0; }
    if (r != func_0065DDB8(h, buf, r)) { func_0065DA00(h); return 0; }
    func_0065DA00(h);
    return 1;
}
/* CSDLIB_CReadFileDefaultPS2_vfunc01 was func_004F70C0 (address 0x004F70C0); evidence: analysis/naming/names.csv */
