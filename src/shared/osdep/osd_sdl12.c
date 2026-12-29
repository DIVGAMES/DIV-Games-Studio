// OSDEP INCLUDE FILE
// CONFIGURED FOR SDL1.2

#include "osd_sdl12.h"
#ifdef LIBRETRO
#include "div_lr.h"
#include <stdio.h>
#include <stdlib.h>
#endif


// key buffer
uint8_t OSDEP_key[2048];
OSDEP_Surface *OSDEP_surface = NULL;
OSDEP_Surface *OSDEP_screen = NULL;
OSDEP_Surface *OSDEP_zoomsurface = NULL;
OSDEP_Color OSDEP_pal[256];

extern int vwidth, vheight;
extern int vga_width, vga_height;

int sw, sh;
int fullscreen = 0;
static uint32_t flags;

// startup / shutdown

void OSDEP_ShowCursor(int show) {
	printf("%s\n",__FUNCTION__ );

	SDL_ShowCursor(show);
}

void AMIGA_Init(void);


#ifdef LIBRETRO
uint32_t div_lr_pixels[DIV_LR_MAX_W * DIV_LR_MAX_H];
int div_lr_width;
int div_lr_height;
static uint32_t div_lr_ticks;
static uint32_t div_lr_usec_frac;
static double div_lr_frame_frac;

void div_lr_reset_clock(void) {
	div_lr_ticks = 0;
	div_lr_usec_frac = 0;
	div_lr_frame_frac = 0;
	div_lr_width = 0;
	div_lr_height = 0;
}

void div_lr_add_usec(int64_t usec) {
	uint64_t sum;
	if (usec <= 0)
		return;
	sum = (uint64_t)div_lr_usec_frac + (uint64_t)usec;
	div_lr_ticks += (uint32_t)(sum / 1000);
	div_lr_usec_frac = (uint32_t)(sum % 1000);
}

void div_lr_advance_time(double frame_ms) {
	div_lr_frame_frac += frame_ms * 1000.0;
	if (div_lr_frame_frac >= 1.0) {
		int64_t whole = (int64_t)div_lr_frame_frac;
		div_lr_frame_frac -= (double)whole;
		div_lr_add_usec(whole);
	}
}

static void div_lr_publish(SDL_Surface *s) {
	int x, y, w, h;
	SDL_Color *colors = NULL;
	if (!s || !s->pixels)
		return;
	w = s->w;
	h = s->h;
	if (w < 1 || h < 1 || w > DIV_LR_MAX_W || h > DIV_LR_MAX_H)
		return;
	if (s->format && s->format->palette)
		colors = s->format->palette->colors;
	for (y = 0; y < h; y++) {
		Uint8 *row = (Uint8 *)s->pixels + y * s->pitch;
		uint32_t *dst = div_lr_pixels + y * w;
		for (x = 0; x < w; x++) {
			Uint8 i = row[x];
			Uint8 r = i, g = i, b = i;
			if (colors) {
				r = colors[i].r;
				g = colors[i].g;
				b = colors[i].b;
			}
			dst[x] = 0xff000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
		}
	}
	div_lr_width = w;
	div_lr_height = h;
	if (getenv("DIV_LR_DUMP")) {
		FILE *ppm = fopen("/tmp/div-lr-frame.ppm", "wb");
		if (ppm) {
			fprintf(ppm, "P6\n%d %d\n255\n", w, h);
			for (y = 0; y < h; y++) {
				uint32_t *src = div_lr_pixels + y * w;
				for (x = 0; x < w; x++) {
					unsigned char rgb[3];
					rgb[0] = (src[x] >> 16) & 255;
					rgb[1] = (src[x] >> 8) & 255;
					rgb[2] = src[x] & 255;
					fwrite(rgb, 1, 3, ppm);
				}
			}
			fclose(ppm);
		}
	}
}
#endif

void OSDEP_Init(void) {

#ifdef LIBRETRO
	setenv("SDL_VIDEODRIVER", "dummy", 1);
	setenv("SDL_AUDIODRIVER", "dummy", 1);
	SDL_Init(SDL_INIT_TIMER | SDL_INIT_VIDEO);
	printf("SDL INIT LIBRETRO");
	return;
#endif

#if !defined (GP2X) && !defined (PS2) && !defined (PSP) 
  SDL_putenv("SDL_VIDEO_WINDOW_POS=center"); 
#endif

	SDL_Init( SDL_INIT_EVERYTHING);

}

void OSDEP_Quit(void) {
	if (OSDEP_screen && OSDEP_screen != OSDEP_surface)
		SDL_FreeSurface(OSDEP_screen);
	OSDEP_screen = NULL;

	if(OSDEP_surface != NULL) {
		SDL_FreeSurface(OSDEP_surface);
		OSDEP_surface = NULL;
	}
	
	SDL_Quit();
}

// Timer
uint32_t OSDEP_GetTicks(void) {
#ifdef LIBRETRO
	return div_lr_ticks;
#else
	return SDL_GetTicks();
#endif
}

// Display
void OSDEP_SetCaption(char *title, char *icon) {
	SDL_WM_SetCaption((const char *)title, (const char *)icon);

}

OSDEP_VMode ** OSDEP_ListModes(void) {
	SDL_Rect **modes;
	int i;
	static OSDEP_VMode *smodes[1024];
	modes = SDL_ListModes(NULL, SDL_FULLSCREEN|SDL_HWSURFACE);
	

	if(modes == (SDL_Rect **)0) {
		return NULL;
	}

	if(modes == (SDL_Rect **)-1) {
		return -1;
	}

	for(i=0;modes[i];++i) {
		if(modes[i]) {
			smodes[i]=(OSDEP_VMode*)malloc(sizeof(OSDEP_VMode));
			smodes[i]->w = modes[i]->w;
			smodes[i]->h = modes[i]->h;
		} else {
			smodes[i]=NULL;
		}
	}

	return smodes;
}

void OSDEP_WarpMouse(int x, int y) {
	SDL_WarpMouse(x, y);
}

int OSDEP_IsFullScreen(void) {
	if (OSDEP_screen->flags & SDL_FULLSCREEN) return 1; // return true if surface is fullscreen
    return 0; // Return false if surface is windowed

}

OSDEP_Surface * OSDEP_SetVideoMode(int width, int height, int bpp, char fs) {
//	fprintf(stdout,"%s %d %d\n",__FUNCTION__,width, height);
	// clear event queue

	SDL_Event event;

	while(SDL_PollEvent(&event)) {
		fs=fs;
	}

	if(fs) {
		flags = SDL_FULLSCREEN | SDL_HWSURFACE | SDL_DOUBLEBUF;
	} else {
		flags = SDL_SWSURFACE | SDL_RESIZABLE;
	}

	fullscreen = fs;
	// vwidth = width;
	// vheight = height;

	if (OSDEP_screen && OSDEP_screen != OSDEP_surface)
		SDL_FreeSurface(OSDEP_screen);
	if (OSDEP_surface)
		SDL_FreeSurface(OSDEP_surface);
	OSDEP_screen = NULL;
	OSDEP_surface = NULL;

#ifdef LIBRETRO
	(void)flags;
	OSDEP_surface = SDL_CreateRGBSurface(SDL_SWSURFACE, width, height, 8, 0, 0, 0, 0);
	OSDEP_screen = OSDEP_surface;
	sw = width;
	sh = height;
	return OSDEP_surface;
#endif
	OSDEP_screen = SDL_SetVideoMode(width, height, bpp, flags);
#ifndef __EMSCRIPTEN__
	OSDEP_surface = SDL_CreateRGBSurface(0, width, height, 8,
		0,0,0,0);
#endif
	sw = width;
	sh = height;	
#ifdef __EMSCRIPTEN__
	return OSDEP_screen;
#endif
	return OSDEP_surface;
}


void OSDEP_UpdateRect(SDL_Surface *screen, Sint32 x, Sint32 y, Sint32 w, Sint32 h) {
	SDL_UpdateRect(screen, x, y, w, h);
}

void OSDEP_Flip(OSDEP_Surface *s) {

#ifdef LIBRETRO
	div_lr_publish(s);
	return;
#endif

#ifdef __EMSCRIPTEN__
		SDL_Flip(OSDEP_screen);
		return;
#endif	

	if((vwidth == vga_width && vheight == vga_height) || (vwidth == 0 && vheight == 0)) {
		SDL_BlitSurface(s, NULL, OSDEP_screen, NULL);
	} else {
		OSDEP_zoomsurface = zoomSurface(s, (float)vwidth/vga_width, (float)vheight/vga_height, 1);
		// Clear screen
		SDL_FillRect(OSDEP_screen, NULL, 0);
		SDL_BlitSurface(OSDEP_zoomsurface, NULL, OSDEP_screen, NULL);
		SDL_FreeSurface(OSDEP_zoomsurface);

		if(sw !=vwidth || sh !=vheight) {
			SDL_FreeSurface(OSDEP_screen);
			SDL_putenv("SDL_VIDEO_WINDOW_POS=default"); 
			if(OSDEP_screen!=NULL) {
				SDL_FreeSurface(OSDEP_screen);
				OSDEP_screen = NULL;
			}
			//OSDEP_screen = OSDEP_SetVideoMode(width, height, 8, fullscreen); 
			fprintf(stdout,"%s %d %d\n",__FUNCTION__, vwidth, vheight);
			if(OSDEP_screen!=NULL) {
				SDL_FreeSurface(OSDEP_screen);
			}
			OSDEP_screen = SDL_SetVideoMode(vwidth,vheight,8, flags);
			OSDEP_SetPalette(OSDEP_screen, OSDEP_pal, 0, 256);
			sw = vwidth;
			sh = vheight;
		}
	}
	SDL_Flip(OSDEP_screen);
}

int OSDEP_SetPalette(OSDEP_Surface *surface, OSDEP_Color *colors, int firstcolor, int ncolors) {

	memcpy(OSDEP_pal, colors, 256*sizeof(OSDEP_Color));
	SDL_SetPalette(OSDEP_screen, SDL_LOGPAL|SDL_PHYSPAL, colors, 0,256);
	return SDL_SetPalette(surface, SDL_LOGPAL|SDL_PHYSPAL, colors, 0, 256);
}

// Joysticks
int32_t OSDEP_NumJoysticks(void) {
	return SDL_NumJoysticks();
}

int OSDEP_JoystickNumButtons(int n) {
	return SDL_JoystickNumButtons(n);
}

int OSDEP_JoystickNumHats(int n) {
	return SDL_JoystickNumHats(n);
}

int OSDEP_JoystickNumAxes(int n) {
	return SDL_JoystickNumAxes(n);
}

uint8_t OSDEP_JoystickGetButton(OSDEP_Joystick *joystick, int button) {
	return SDL_JoystickGetButton(joystick, button);
}

int16_t OSDEP_JoystickGetAxis(OSDEP_Joystick *joystick, int axis) {
	return SDL_JoystickGetAxis(joystick, axis);

}
OSDEP_Joystick * OSDEP_JoystickOpen(int n) {
	return SDL_JoystickOpen(n);
}

void OSDEP_JoystickClose(OSDEP_Joystick *joy) {
	SDL_JoystickClose(joy);
	return;
}

char * OSDEP_JoystickName(int n) {
	return SDL_JoystickName(n);
}

void OSDEP_keyInit(void) {

	printf("SDL KEY INIT\n");
//	exit(0);
#ifndef __EMSCRIPTEN__
	SDL_EnableUNICODE( SDL_ENABLE );  
#endif
	SDL_EnableKeyRepeat( 250,  SDL_DEFAULT_REPEAT_INTERVAL);
	
	OSDEP_key[SDLK_ESCAPE]=1;
	OSDEP_key[SDLK_F1]=59;
	OSDEP_key[SDLK_F2]=60;
	OSDEP_key[SDLK_F3]=61;
	OSDEP_key[SDLK_F4]=62;
	OSDEP_key[SDLK_F5]=63;
	OSDEP_key[SDLK_F6]=64;
	OSDEP_key[SDLK_F7]=65;
	OSDEP_key[SDLK_F8]=66;
	OSDEP_key[SDLK_F9]=67;
	OSDEP_key[SDLK_F10]=68;
	OSDEP_key[SDLK_F11]=87;
	OSDEP_key[SDLK_F12]=88;
	OSDEP_key[SDLK_PRINT]=55;
	OSDEP_key[SDLK_SCROLLOCK]=70;

	OSDEP_key[SDLK_BACKQUOTE]=41;
	OSDEP_key[SDLK_UP]=72;
	OSDEP_key[SDLK_DOWN]=80;
	OSDEP_key[SDLK_LEFT]=75;
	OSDEP_key[SDLK_RIGHT]=77;

	OSDEP_key[SDLK_1]=2;
	OSDEP_key[SDLK_2]=3;
	OSDEP_key[SDLK_3]=4;
	OSDEP_key[SDLK_4]=5;
	OSDEP_key[SDLK_5]=6;
	OSDEP_key[SDLK_6]=7;
	OSDEP_key[SDLK_7]=8;
	OSDEP_key[SDLK_8]=9;
	OSDEP_key[SDLK_9]=10;
	OSDEP_key[SDLK_0]=11;
	OSDEP_key[SDLK_MINUS]=12;
	OSDEP_key[SDLK_PLUS]=13;
	OSDEP_key[SDLK_BACKSPACE]=14;


	OSDEP_key[SDLK_TAB]=15;
	OSDEP_key[SDLK_q]=16;
	OSDEP_key[SDLK_w]=17;
	OSDEP_key[SDLK_e]=18;
	OSDEP_key[SDLK_r]=19;
	OSDEP_key[SDLK_t]=20;
	OSDEP_key[SDLK_y]=21;
	OSDEP_key[SDLK_u]=22;
	OSDEP_key[SDLK_i]=23;
	OSDEP_key[SDLK_o]=24;
	OSDEP_key[SDLK_p]=25;
	OSDEP_key[SDLK_LEFTBRACKET]=26;
	OSDEP_key[SDLK_RIGHTBRACKET]=27;
	OSDEP_key[SDLK_RETURN]=28;

	OSDEP_key[SDLK_CAPSLOCK]=58;
	OSDEP_key[SDLK_a]=30;
	OSDEP_key[SDLK_s]=31;
	OSDEP_key[SDLK_d]=32;
	OSDEP_key[SDLK_f]=33;
	OSDEP_key[SDLK_g]=34;
	OSDEP_key[SDLK_h]=35;
	OSDEP_key[SDLK_j]=36;
	OSDEP_key[SDLK_k]=37;
	OSDEP_key[SDLK_l]=38;
	OSDEP_key[SDLK_SEMICOLON]=39;
	OSDEP_key[SDLK_QUOTE]=40;
	OSDEP_key[SDLK_BACKSLASH]=43;

	OSDEP_key[SDLK_LSHIFT]=42;
	OSDEP_key[SDLK_z]=44;
	OSDEP_key[SDLK_x]=45;
	OSDEP_key[SDLK_c]=46;
	OSDEP_key[SDLK_v]=47;
	OSDEP_key[SDLK_b]=48;
	OSDEP_key[SDLK_n]=49;
	OSDEP_key[SDLK_m]=50;
	OSDEP_key[SDLK_COMMA]=51;
	OSDEP_key[SDLK_PERIOD]=51;
	OSDEP_key[SDLK_SLASH]=51;
	OSDEP_key[SDLK_RSHIFT]=54;

	OSDEP_key[SDLK_LCTRL]=29;
	OSDEP_key[SDLK_RCTRL]=29;
	OSDEP_key[SDLK_LALT]=56;
	OSDEP_key[SDLK_RALT]=56;
	OSDEP_key[SDLK_SPACE]=57;
	OSDEP_key[SDLK_INSERT]=82;
	OSDEP_key[SDLK_HOME]=71;
	OSDEP_key[SDLK_PAGEUP]=73;
	OSDEP_key[SDLK_DELETE]=83;
	OSDEP_key[SDLK_END]=79;
	OSDEP_key[SDLK_PAGEDOWN]=81;

	OSDEP_key[SDLK_NUMLOCK]=69;

	OSDEP_key[SDLK_KP_DIVIDE]=53;
	OSDEP_key[SDLK_KP_MULTIPLY]=53;
	OSDEP_key[SDLK_KP_MINUS]=74;

	OSDEP_key[SDLK_NUMLOCK]=69;
	OSDEP_key[SDLK_BACKSLASH]=53;
	OSDEP_key[SDLK_KP_ENTER]=28;
	OSDEP_key[SDLK_KP_MULTIPLY]=55;
	OSDEP_key[SDLK_KP_MINUS]=74;
	OSDEP_key[SDLK_KP_PLUS]=78;
	OSDEP_key[SDLK_KP_ENTER]=28;


//OSDEP_key[SDLK_LSHIFT]=43;

#ifdef NOTYET
//const _wave=41
const _c_center=76
#endif

}
