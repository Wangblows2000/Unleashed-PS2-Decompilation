#ifndef DC_ADX_H
#define DC_ADX_H
/* CRI ADX (type 3, 4-bit) decoder + AICA streaming via KOS snd_stream.
 * Basis for the CRI ADXT replacement; reads through the ADXF layer. */
#include <stdint.h>
typedef struct {
    uint32_t data_start, channels, rate, samples, loop_on, loop_start, loop_end;
    int32_t  coef1, coef2;          /* 12-bit fixed point predictor coefficients */
    uint32_t version;               /* header version: 3 and 4 round the prediction differently */
} dc_adx_info;
int  dc_adx_parse(const uint8_t *hdr, uint32_t len, dc_adx_info *out);
/* Decode one 18-byte frame per channel (32 samples each) into interleaved PCM. */
void dc_adx_decode_frame(const dc_adx_info *in, const uint8_t *frames, int16_t *pcm, int32_t hist[][2]);
int  dc_adx_play(const char *path);   /* streams a disc ADX by name, looping per header; 0 ok */
void dc_adx_poll(void);               /* call once per frame */
void dc_adx_stop(void);
uint32_t dc_adx_position(void);       /* samples played (for movie sync / tests) */
#endif
