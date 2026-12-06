#include "common.h"
extern "C" char D_007F0AF8[];
extern "C" char D_007F0B08[];
extern "C" char D_007F0B18[];
extern "C" char D_007F0B28[];
extern "C" char D_007F0B38[];
extern "C" char D_007F0B48[];
extern "C" char D_007EFF08[];
extern u8 D_00873470;
extern u8 D_00871C5C;
extern "C" int func_00216E60(void* a);
extern "C" void func_00216E00(void* a, void* b);
extern "C" void func_00216F00(void* a);
extern "C" void func_00217140(void* a);
extern "C" void func_00217220(void* a);
extern "C" void func_00218350(void* a, void* b, int c);
extern "C" void* func_00222FE0(void* a, void* b);
extern "C" void LoadNcpFilesFromArchive(void* a, int b);
extern "C" int func_003ADD20(void* a);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void* a);
extern "C" void func_003AD850(char* self, int arg) {
    if (func_00216E60(self + 0x5E4)) return;
    LoadNcpFilesFromArchive(*(void**)(self + 0xC), arg);
    if (func_003ADD20(self)) {
        s8 x = func_0047DAA0(func_0047D8A0());
        switch (x) {
        case 0: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0AF8)); break;
        case 1:
        case 2: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0B08)); break;
        case 3: case 4: case 5: case 6: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0B18)); break;
        }
    } else {
        int v = D_00873470 ? 2 : 1;
        switch (v) {
        case 0: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0B28)); break;
        case 1: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0B38)); break;
        case 2: func_00216E00(self + 0x5E4, func_00222FE0(*(void**)(self + 0xC), D_007F0B48)); break;
        }
    }
    if (func_00216E60(self + 0x5E4)) {
        func_00216F00(self + 0x5E4);
        func_00217140(self + 0x5E4);
        func_00217220(self + 0x5E4);
        if (D_00871C5C) func_00218350(self + 0x5E4, D_007EFF08, 0);
    }
}
