#include "common.h"
// Two-step loader state machine (TENTATIVE): state 0 formats a path from D_007A94A0 into a cleared
// 256-byte buffer and starts a request on self+0x58; state 1 waits for it (func_000FD610), then installs
// the results. Returns 1 when finished.
extern "C" char D_007A94A0[];
extern "C" void HeapStack_Push(s32 n);
extern "C" void HeapStack_Pop(void);
extern "C" s32 func_000FD610(void* q);
extern "C" char* func_000FDA10(void* q, s32 i);
extern "C" void func_002A3540(void* d, void* s);
extern "C" void* func_00364F90(void);
extern "C" void func_00365030(void* a, void* b);
extern "C" void func_000FD190(void* q);
extern "C" void func_00681230(char* d, char* f);
extern "C" void func_000FD460(void* q, s32 a, s32 b, s32 c, s32 d);
extern "C" s32 StartupDump_UpdateLoad(char* self) {
    s32 r = 0;
    HeapStack_Push(0xB);
    switch (*(u8*)(self + 0x84)) {
    case 0: {
        char buf[0x100] = {0};
        func_00681230(buf, D_007A94A0);
        func_000FD460(self + 0x58, 1, 0xB, 0, 0);
        (*(u8*)(self + 0x84))++;
        break;
    }
    case 1:
        if (func_000FD610(self + 0x58)) {
            func_002A3540(self + 0xD4, *(void**)(func_000FDA10(self + 0x58, 1) + 0x14));
            *(char**)(self + 0xD0) = self + 0xD4;
            void* x = func_00364F90();
            func_00365030(x, func_000FDA10(self + 0x58, 3));
            func_000FD190(self + 0x58);
            r = 1;
            (*(u8*)(self + 0x84))++;
        }
        break;
    default:
        r = 1;
        break;
    }
    HeapStack_Pop();
    return r;
}
/* StartupDump_UpdateLoad was func_0010D020 (address 0x0010D020); evidence: analysis/naming/names.csv */
