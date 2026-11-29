#include "common.h"
extern "C" char D_007CB870[];
extern "C" void* func_0028DEF0(s32 size, const char* file, s32 line);
extern "C" void func_0067EB10(void* dst, const void* src, s32 n);
extern "C" void func_0028C020(void* p, s32 n);
extern "C" void func_0028D210(void** outA, s32* sizeA, void** outB, s32* sizeB, s32* flag, char* data, s32 size) {
    if (*(s32*)data == 0x43504146) {
        s32 n = *(s32*)(data + 4);
        data += 8;
        *outA = func_0028DEF0(n, D_007CB870, 0x1FE);
        *sizeA = n;
        func_0067EB10(*outA, data, n);
        data += n;
        s32 m = *(s32*)data;
        data += 4;
        *outB = func_0028DEF0(m, D_007CB870, 0x207);
        *sizeB = m;
        func_0067EB10(*outB, data, m);
        *flag = 1;
    } else if (*(s32*)data == 0x46415043) {
        s32 n = *(s32*)(data + 4);
        data += 8;
        func_0028C020(&n, 4);
        *outA = func_0028DEF0(n, D_007CB870, 0x217);
        *sizeA = n;
        func_0067EB10(*outA, data, n);
        data += n;
        n = *(s32*)data;
        data += 4;
        func_0028C020(&n, 4);
        *outB = func_0028DEF0(n, D_007CB870, 0x221);
        *sizeB = n;
        func_0067EB10(*outB, data, n);
        *flag = 1;
    } else {
        *outB = 0;
        *outA = func_0028DEF0(size, D_007CB870, 0x22B);
        *sizeA = size;
        *sizeB = 0;
        func_0067EB10(*outA, data, size);
        *flag = 0;
    }
}
