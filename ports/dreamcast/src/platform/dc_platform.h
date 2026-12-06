#ifndef DC_PLATFORM_H
#define DC_PLATFORM_H
/* Dreamcast platform layer. Kept separate from retained game code. */
void dc_platform_init(void);
void dc_platform_selftest(void);
void dc_platform_begin_frame(void);
void dc_platform_end_frame(void);
int  dc_platform_exit_requested(void);
#endif
