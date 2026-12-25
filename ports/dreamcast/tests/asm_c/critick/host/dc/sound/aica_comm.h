/* Host stub: the KOS AICA driver command layout src/platform/dc_rna.c builds (its driver path; the host test runs the
 * direct path). */
#ifndef HOSTSTUB_AICA_COMM_H
#define HOSTSTUB_AICA_COMM_H
#include <stdint.h>
typedef struct { uint32_t cmd, size, cmd_id, timestamp; uint8_t cmd_data[]; } aica_cmd_t;
typedef struct { uint32_t cmd, base, type, length, loop, loopstart, loopend, freq, vol, pan, pos; } aica_channel_t;
#define AICA_CMDSTR_CHANNEL(T, CMDR, CHANR) uint8_t T[sizeof(aica_cmd_t) + sizeof(aica_channel_t)]; \
    aica_cmd_t *CMDR = (aica_cmd_t *)T; aica_channel_t *CHANR = (aica_channel_t *)(CMDR->cmd_data)
#define AICA_CMDSTR_CHANNEL_SIZE ((sizeof(aica_cmd_t) + sizeof(aica_channel_t)) / 4)
#define AICA_CMD_CHAN 0x00000004
#define AICA_CH_CMD_START 0x00000001
#define AICA_CH_CMD_STOP 0x00000002
#define AICA_CH_CMD_UPDATE 0x00000003
#define AICA_CH_UPDATE_SET_FREQ 0x00000100
#define AICA_CH_UPDATE_SET_VOL 0x00000200
#define AICA_CH_UPDATE_SET_PAN 0x00000400
#define AICA_SM_16BIT 0
#endif
