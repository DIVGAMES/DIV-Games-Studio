#ifndef DIV_LR_H
#define DIV_LR_H

#include <stdint.h>

#define DIV_LR_MAX_W 1280
#define DIV_LR_MAX_H 1024

extern uint32_t div_lr_pixels[DIV_LR_MAX_W * DIV_LR_MAX_H];
extern int div_lr_width;
extern int div_lr_height;

int div_lr_boot(const char *path);
void div_lr_frame(void);
void div_lr_unload_music(void);

int div1_lr_boot(const char *path);
int div1_lr_frame(void);
void div1_lr_unload(void);
void div1_lr_exit(int status);
/* Add real elapsed time, in microseconds, to the DIV clock. */
void div_lr_add_usec(int64_t usec);
void div_lr_reset_clock(void);
/* Advance the DIV clock by one game frame in milliseconds. */
void div_lr_advance_time(double frame_ms);
/* Mix DIV sound effects into interleaved stereo S16 frames. */
void div_lr_mix_audio(int16_t *stereo, int frames);

#endif
