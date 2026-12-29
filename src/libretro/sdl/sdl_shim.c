#include "SDL.h"
#include "SDL_mixer.h"
#include "div_lr.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_LIBOPENMPT
#include <libopenmpt/libopenmpt.h>
#endif

#define MAX_SURFACE_DIMENSION 4096
#define MIX_RATE 44100
#define MIX_CH 32
#define MIX_CHUNK 512

static char sdl_err[128];
static SDL_Event evq[64];
static int ev_head, ev_tail, ev_count;

static void set_err(const char *s) {
	snprintf(sdl_err, sizeof(sdl_err), "%s", s ? s : "");
}

char *SDL_GetError(void) { return sdl_err; }

int SDL_Init(Uint32 flags) {
	(void)flags;
	return 0;
}

void SDL_Quit(void) {}

void SDL_Delay(Uint32 ms) { (void)ms; }

int SDL_putenv(const char *variable) {
	(void)variable;
	return 0;
}

int SDL_ShowCursor(int toggle) {
	(void)toggle;
	return 0;
}

void SDL_WM_SetCaption(const char *title, const char *icon) {
	(void)title;
	(void)icon;
}

void SDL_WarpMouse(Uint16 x, Uint16 y) {
	(void)x;
	(void)y;
}

int SDL_WM_GrabInput(int mode) {
	(void)mode;
	return SDL_GRAB_OFF;
}

int SDL_EnableUNICODE(int enable) {
	(void)enable;
	return 0;
}

int SDL_EnableKeyRepeat(int delay, int interval) {
	(void)delay;
	(void)interval;
	return 0;
}

extern uint32_t OSDEP_GetTicks(void);

Uint32 SDL_GetTicks(void) { return OSDEP_GetTicks(); }

static void mask_shift(Uint32 mask, Uint8 *shift, Uint8 *loss) {
	Uint8 s = 0, bits = 0;
	if (!mask) {
		*shift = 0;
		*loss = 8;
		return;
	}
	while ((mask & 1u) == 0) {
		mask >>= 1;
		s++;
	}
	*shift = s;
	while (mask & 1u) {
		mask >>= 1;
		bits++;
	}
	*loss = (Uint8)(8 - bits);
}

SDL_Surface *SDL_CreateRGBSurface(Uint32 flags, int width, int height, int depth,
	Uint32 Rmask, Uint32 Gmask, Uint32 Bmask, Uint32 Amask) {
	SDL_Surface *s;
	int bpp;
	if (width < 1)
		width = 1;
	if (height < 1)
		height = 1;
	if (width > MAX_SURFACE_DIMENSION)
		width = MAX_SURFACE_DIMENSION;
	if (height > MAX_SURFACE_DIMENSION)
		height = MAX_SURFACE_DIMENSION;
	bpp = depth / 8;
	if (bpp < 1)
		bpp = 1;
	if (bpp > 4)
		bpp = 4;
	if (bpp >= 3 && !Rmask && !Gmask && !Bmask) {
		Rmask = 0x00ff0000u;
		Gmask = 0x0000ff00u;
		Bmask = 0x000000ffu;
		Amask = 0xff000000u;
	}
	s = (SDL_Surface *)calloc(1, sizeof(*s));
	if (!s)
		return NULL;
	s->format = (SDL_PixelFormat *)calloc(1, sizeof(*s->format));
	if (!s->format) {
		free(s);
		return NULL;
	}
	s->flags = flags & ~SDL_HWSURFACE;
	s->w = width;
	s->h = height;
	s->pitch = (Uint16)(width * bpp);
	s->pixels = calloc((size_t)height, s->pitch ? s->pitch : 1);
	s->refcount = 1;
	s->format->BitsPerPixel = (Uint8)(bpp * 8);
	s->format->BytesPerPixel = (Uint8)bpp;
	s->format->Rmask = Rmask;
	s->format->Gmask = Gmask;
	s->format->Bmask = Bmask;
	s->format->Amask = Amask;
	s->format->alpha = 255;
	mask_shift(Rmask, &s->format->Rshift, &s->format->Rloss);
	mask_shift(Gmask, &s->format->Gshift, &s->format->Gloss);
	mask_shift(Bmask, &s->format->Bshift, &s->format->Bloss);
	mask_shift(Amask, &s->format->Ashift, &s->format->Aloss);
	if (bpp == 1) {
		s->format->palette = (SDL_Palette *)calloc(1, sizeof(SDL_Palette));
		if (s->format->palette) {
			s->format->palette->ncolors = 256;
			s->format->palette->colors = (SDL_Color *)calloc(256, sizeof(SDL_Color));
		}
	}
	if (!s->pixels || (bpp == 1 && (!s->format->palette || !s->format->palette->colors))) {
		SDL_FreeSurface(s);
		return NULL;
	}
	return s;
}

void SDL_FreeSurface(SDL_Surface *surface) {
	if (!surface)
		return;
	if (surface->format) {
		if (surface->format->palette) {
			free(surface->format->palette->colors);
			free(surface->format->palette);
		}
		free(surface->format);
	}
	free(surface->pixels);
	free(surface);
}

SDL_Surface *SDL_SetVideoMode(int width, int height, int bpp, Uint32 flags) {
	SDL_Surface *s = SDL_CreateRGBSurface(flags, width, height, bpp ? bpp : 8, 0, 0, 0, 0);
	if (s)
		s->flags |= flags & ~SDL_HWSURFACE;
	return s;
}

SDL_Rect **SDL_ListModes(SDL_PixelFormat *format, Uint32 flags) {
	(void)format;
	(void)flags;
	return (SDL_Rect **)(intptr_t)-1;
}

int SDL_LockSurface(SDL_Surface *surface) {
	(void)surface;
	return 0;
}

void SDL_UnlockSurface(SDL_Surface *surface) { (void)surface; }

int SDL_Flip(SDL_Surface *screen) {
	(void)screen;
	return 0;
}

void SDL_UpdateRect(SDL_Surface *screen, Sint32 x, Sint32 y, Sint32 w, Sint32 h) {
	(void)screen;
	(void)x;
	(void)y;
	(void)w;
	(void)h;
}

static void clip_box(SDL_Surface *s, int *x, int *y, int *w, int *h) {
	if (*x < 0) {
		*w += *x;
		*x = 0;
	}
	if (*y < 0) {
		*h += *y;
		*y = 0;
	}
	if (*x + *w > s->w)
		*w = s->w - *x;
	if (*y + *h > s->h)
		*h = s->h - *y;
	if (*w < 0)
		*w = 0;
	if (*h < 0)
		*h = 0;
}

int SDL_FillRect(SDL_Surface *dst, SDL_Rect *dstrect, Uint32 color) {
	int x, y, w, h, bpp, row;
	if (!dst || !dst->pixels || !dst->format)
		return -1;
	x = dstrect ? dstrect->x : 0;
	y = dstrect ? dstrect->y : 0;
	w = dstrect ? dstrect->w : dst->w;
	h = dstrect ? dstrect->h : dst->h;
	clip_box(dst, &x, &y, &w, &h);
	bpp = dst->format->BytesPerPixel;
	for (row = 0; row < h; row++) {
		Uint8 *p = (Uint8 *)dst->pixels + (y + row) * dst->pitch + x * bpp;
		int col;
		if (bpp == 1) {
			memset(p, (int)(color & 255), (size_t)w);
			continue;
		}
		for (col = 0; col < w; col++) {
			if (bpp == 4)
				memcpy(p, &color, 4);
			else if (bpp == 2) {
				Uint16 c = (Uint16)color;
				memcpy(p, &c, 2);
			} else {
				p[0] = (Uint8)color;
				p[1] = (Uint8)(color >> 8);
				p[2] = (Uint8)(color >> 16);
			}
			p += bpp;
		}
	}
	return 0;
}

Uint32 SDL_MapRGB(const SDL_PixelFormat *format, Uint8 r, Uint8 g, Uint8 b) {
	int i, best, bestd;
	if (!format)
		return 0;
	if (format->BitsPerPixel == 8 && format->palette && format->palette->colors) {
		best = 0;
		bestd = 1 << 30;
		for (i = 0; i < format->palette->ncolors; i++) {
			int dr = (int)format->palette->colors[i].r - r;
			int dg = (int)format->palette->colors[i].g - g;
			int db = (int)format->palette->colors[i].b - b;
			int d = dr * dr + dg * dg + db * db;
			if (d < bestd) {
				bestd = d;
				best = i;
			}
		}
		return (Uint32)best;
	}
	return ((Uint32)(r >> format->Rloss) << format->Rshift) |
		((Uint32)(g >> format->Gloss) << format->Gshift) |
		((Uint32)(b >> format->Bloss) << format->Bshift);
}

void SDL_GetRGB(Uint32 pixel, const SDL_PixelFormat *fmt, Uint8 *r, Uint8 *g, Uint8 *b) {
	if (!fmt) {
		*r = *g = *b = 0;
		return;
	}
	if (fmt->BitsPerPixel == 8 && fmt->palette && pixel < (Uint32)fmt->palette->ncolors) {
		*r = fmt->palette->colors[pixel].r;
		*g = fmt->palette->colors[pixel].g;
		*b = fmt->palette->colors[pixel].b;
		return;
	}
	*r = (Uint8)(((pixel & fmt->Rmask) >> fmt->Rshift) << fmt->Rloss);
	*g = (Uint8)(((pixel & fmt->Gmask) >> fmt->Gshift) << fmt->Gloss);
	*b = (Uint8)(((pixel & fmt->Bmask) >> fmt->Bshift) << fmt->Bloss);
}

int SDL_SetPalette(SDL_Surface *surface, int flags, SDL_Color *colors, int firstcolor, int ncolors) {
	int i;
	(void)flags;
	if (!surface || !surface->format || !surface->format->palette || !colors)
		return 0;
	if (firstcolor < 0)
		firstcolor = 0;
	for (i = 0; i < ncolors; i++) {
		int n = firstcolor + i;
		if (n < 0 || n >= surface->format->palette->ncolors)
			break;
		surface->format->palette->colors[n] = colors[i];
	}
	return 1;
}

int SDL_SetColors(SDL_Surface *surface, SDL_Color *colors, int firstcolor, int ncolors) {
	return SDL_SetPalette(surface, SDL_LOGPAL | SDL_PHYSPAL, colors, firstcolor, ncolors);
}

int SDL_SetColorKey(SDL_Surface *surface, Uint32 flag, Uint32 key) {
	if (!surface || !surface->format)
		return -1;
	surface->format->colorkey = key;
	if (flag)
		surface->flags |= SDL_SRCCOLORKEY;
	else
		surface->flags &= ~SDL_SRCCOLORKEY;
	return 0;
}

int SDL_SetAlpha(SDL_Surface *surface, Uint32 flag, Uint8 alpha) {
	if (!surface || !surface->format)
		return -1;
	surface->format->alpha = alpha;
	if (flag)
		surface->flags |= SDL_SRCALPHA;
	else
		surface->flags &= ~SDL_SRCALPHA;
	return 0;
}

int SDL_BlitSurface(SDL_Surface *src, SDL_Rect *srcrect, SDL_Surface *dst, SDL_Rect *dstrect) {
	int sx, sy, dx, dy, w, h, row, col;
	int sbpp, dbpp;
	if (!src || !dst || !src->pixels || !dst->pixels || !src->format || !dst->format)
		return -1;
	sx = srcrect ? srcrect->x : 0;
	sy = srcrect ? srcrect->y : 0;
	w = srcrect ? srcrect->w : src->w;
	h = srcrect ? srcrect->h : src->h;
	dx = dstrect ? dstrect->x : 0;
	dy = dstrect ? dstrect->y : 0;
	if (sx < 0) {
		w += sx;
		dx -= sx;
		sx = 0;
	}
	if (sy < 0) {
		h += sy;
		dy -= sy;
		sy = 0;
	}
	if (dx < 0) {
		w += dx;
		sx -= dx;
		dx = 0;
	}
	if (dy < 0) {
		h += dy;
		sy -= dy;
		dy = 0;
	}
	if (sx + w > src->w)
		w = src->w - sx;
	if (sy + h > src->h)
		h = src->h - sy;
	if (dx + w > dst->w)
		w = dst->w - dx;
	if (dy + h > dst->h)
		h = dst->h - dy;
	if (w <= 0 || h <= 0)
		return 0;
	sbpp = src->format->BytesPerPixel;
	dbpp = dst->format->BytesPerPixel;
	for (row = 0; row < h; row++) {
		Uint8 *sp = (Uint8 *)src->pixels + (sy + row) * src->pitch + sx * sbpp;
		Uint8 *dp = (Uint8 *)dst->pixels + (dy + row) * dst->pitch + dx * dbpp;
		if (sbpp == dbpp) {
			memcpy(dp, sp, (size_t)w * sbpp);
			continue;
		}
		for (col = 0; col < w; col++) {
			Uint8 r, g, b;
			Uint32 pix = 0, out;
			if (sbpp == 1)
				pix = sp[0];
			else if (sbpp == 4)
				memcpy(&pix, sp, 4);
			else if (sbpp == 2)
				pix = sp[0] | ((Uint32)sp[1] << 8);
			SDL_GetRGB(pix, src->format, &r, &g, &b);
			out = SDL_MapRGB(dst->format, r, g, b);
			if (dbpp == 1)
				dp[0] = (Uint8)out;
			else if (dbpp == 4)
				memcpy(dp, &out, 4);
			else if (dbpp == 2) {
				Uint16 c = (Uint16)out;
				memcpy(dp, &c, 2);
			}
			sp += sbpp;
			dp += dbpp;
		}
	}
	return 0;
}

static int rd16(const Uint8 *p) { return p[0] | (p[1] << 8); }
static Uint32 rd32(const Uint8 *p) {
	return p[0] | ((Uint32)p[1] << 8) | ((Uint32)p[2] << 16) | ((Uint32)p[3] << 24);
}

static void bmp_write_u32(Uint8 *p, Uint32 value) {
	p[0] = (Uint8)value;
	p[1] = (Uint8)(value >> 8);
	p[2] = (Uint8)(value >> 16);
	p[3] = (Uint8)(value >> 24);
}

static int save_bmp(SDL_Surface *surface, SDL_RWops *dst) {
	Uint8 header[54] = {'B', 'M'};
	SDL_Palette *palette;
	int bpp, colors, bmp_bpp, row_bytes, stride;
	uint64_t image_size;
	Uint32 pixel_offset;
	Uint8 *row;

	if (!surface || !surface->format || !surface->pixels || !dst || !dst->write) {
		set_err("Invalid BMP surface or output stream");
		return -1;
	}
	bpp = surface->format->BytesPerPixel;
	palette = surface->format->palette;
	colors = palette ? palette->ncolors : 0;
	if (bpp < 1 || bpp > 4 || surface->w < 1 || surface->h < 1 ||
	    surface->w > surface->pitch / bpp ||
	    (bpp == 1 && (colors < 1 || colors > 256 || !palette->colors))) {
		set_err("Unsupported BMP surface format");
		return -1;
	}
	if (bpp != 1)
		colors = 0;
	bmp_bpp = bpp == 1 ? 1 : 3;
	row_bytes = surface->w * bmp_bpp;
	stride = (row_bytes + 3) & ~3;
	image_size = (uint64_t)stride * surface->h;
	pixel_offset = sizeof(header) + colors * 4;
	if (image_size > UINT32_MAX - pixel_offset) {
		set_err("BMP image is too large");
		return -1;
	}
	row = calloc(1, (size_t)stride);
	if (!row) {
		set_err("Out of memory saving BMP");
		return -1;
	}

	bmp_write_u32(header + 2, pixel_offset + (Uint32)image_size);
	bmp_write_u32(header + 10, pixel_offset);
	bmp_write_u32(header + 14, 40);
	bmp_write_u32(header + 18, (Uint32)surface->w);
	bmp_write_u32(header + 22, (Uint32)surface->h);
	header[26] = 1;
	header[28] = (Uint8)(bmp_bpp * 8);
	bmp_write_u32(header + 34, (Uint32)image_size);
	bmp_write_u32(header + 46, (Uint32)colors);
	if (dst->write(dst, header, 1, sizeof(header)) != sizeof(header))
		goto write_error;
	for (int i = 0; i < colors; i++) {
		const SDL_Color *color = &palette->colors[i];
		Uint8 entry[4] = {color->b, color->g, color->r, 0};
		if (dst->write(dst, entry, 1, sizeof(entry)) != sizeof(entry))
			goto write_error;
	}
	for (int y = surface->h - 1; y >= 0; y--) {
		const Uint8 *src = (const Uint8 *)surface->pixels + (size_t)y * surface->pitch;
		if (bpp == 1) {
			memcpy(row, src, (size_t)row_bytes);
		} else {
			for (int x = 0; x < surface->w; x++, src += bpp) {
				Uint32 pixel;
				if (bpp == 2) {
					Uint16 value;
					memcpy(&value, src, sizeof(value));
					pixel = value;
				} else if (bpp == 3) {
					pixel = src[0] | ((Uint32)src[1] << 8) | ((Uint32)src[2] << 16);
				} else {
					memcpy(&pixel, src, sizeof(pixel));
				}
				Uint8 *bgr = row + x * 3;
				SDL_GetRGB(pixel, surface->format, bgr + 2, bgr + 1, bgr);
			}
		}
		if (dst->write(dst, row, 1, stride) != stride)
			goto write_error;
	}
	free(row);
	return 0;

write_error:
	free(row);
	set_err("Could not write BMP data");
	return -1;
}

int SDL_SaveBMP_RW(SDL_Surface *surface, SDL_RWops *dst, int freedst) {
	int result = save_bmp(surface, dst);
	if (freedst && dst && dst->close && dst->close(dst) != 0 && result == 0) {
		set_err("Could not close BMP output");
		return -1;
	}
	return result;
}

int SDL_SaveBMP(SDL_Surface *surface, const char *file) {
	SDL_RWops *dst = SDL_RWFromFile(file, "wb");
	return dst ? SDL_SaveBMP_RW(surface, dst, 1) : -1;
}

enum {
	BMP_RGB = 0,
	BMP_RLE8 = 1,
	BMP_RLE4 = 2,
	BMP_BITFIELDS = 3,
	BMP_ALPHA_BITFIELDS = 6
};

typedef struct {
	Uint32 mask, max;
	unsigned shift;
} BmpChannel;

static int bmp_set_channels(BmpChannel channels[4], const Uint32 masks[4], int depth) {
	Uint32 used = 0;
	Uint32 valid_bits = depth == 16 ? UINT16_MAX : UINT32_MAX;
	for (int i = 0; i < 4; i++) {
		Uint32 mask = masks[i];
		if (mask == 0 && i == 3)
			continue;
		if (!mask || (mask & (used | ~valid_bits)))
			return 0;
		used |= mask;
		channels[i].mask = mask;
		while ((mask & 1u) == 0) {
			mask >>= 1;
			channels[i].shift++;
		}
		if (mask & (mask + 1))
			return 0;
		channels[i].max = mask;
	}
	return 1;
}

static Uint32 bmp_channel(Uint32 pixel, const BmpChannel *channel) {
	Uint32 value = (pixel & channel->mask) >> channel->shift;
	return (Uint32)(((uint64_t)value * 255 + channel->max / 2) / channel->max);
}

static unsigned bmp_index(const Uint8 *data, int x, int depth) {
	if (depth == 8)
		return data[x];
	if (depth == 4)
		return (data[x / 2] >> (x % 2 ? 0 : 4)) & 15u;
	return (data[x / 8] >> (7 - x % 8)) & 1u;
}

static int bmp_read_rle(SDL_RWops *src, SDL_Surface *surface, int depth, unsigned colors) {
	int x = 0, y = surface->h - 1;
	Uint8 command[2], literals[256];

	while (src->read(src, command, 1, 2) == 2) {
		int count = command[0];
		if (count == 0) {
			switch (command[1]) {
			case 0: /* End of row */
				if (y < 0)
					return 0;
				x = 0;
				y--;
				continue;
			case 1: /* End of bitmap */
				return 1;
			case 2: /* Delta from the current pixel */
				if (src->read(src, command, 1, 2) != 2 ||
				    command[0] > surface->w - x || command[1] > y)
					return 0;
				x += command[0];
				y -= command[1];
				continue;
			default:
				count = command[1];
				int bytes = (count * depth + 7) / 8;
				bytes += bytes & 1;
				if (src->read(src, literals, 1, bytes) != bytes)
					return 0;
			}
		}

		if (y < 0 || count > surface->w - x)
			return 0;
		Uint8 *dst = (Uint8 *)surface->pixels + (size_t)y * surface->pitch + x;
		for (int i = 0; i < count; i++) {
			unsigned index = command[0] ? bmp_index(command + 1, i % (depth == 4 ? 2 : 1), depth)
				: bmp_index(literals, i, depth);
			if (index >= colors)
				return 0;
			dst[i] = (Uint8)index;
		}
		x += count;
	}
	return 0;
}

SDL_Surface *SDL_LoadBMP_RW(SDL_RWops *src, int freesrc) {
	Uint8 header[14], dib[40], *row = NULL;
	Uint32 dib_size, pixel_offset, compression = BMP_RGB, colors = 0;
	Uint32 masks[4] = {0x00ff0000, 0x0000ff00, 0x000000ff, 0};
	BmpChannel channels[4] = {{0}};
	int start = -1, width, height, planes, depth, palette_stride, table_offset, stride, top_down;
	SDL_Surface *surface = NULL;
	const char *error = "Invalid BMP source stream";

	if (!src || !src->read || !src->seek || (start = src->seek(src, 0, SEEK_CUR)) < 0)
		goto done;
	error = "Invalid or truncated BMP header";
	if (src->read(src, header, 1, sizeof(header)) != sizeof(header) ||
	    header[0] != 'B' || header[1] != 'M' || src->read(src, dib, 1, 4) != 4)
		goto done;
	pixel_offset = rd32(header + 10);
	dib_size = rd32(dib);
	if (pixel_offset < sizeof(header) || dib_size > pixel_offset - sizeof(header) ||
	    pixel_offset > (Uint32)(INT_MAX - start))
		goto done;

	if (dib_size == 12) {
		if (src->read(src, dib + 4, 1, 8) != 8)
			goto done;
		width = rd16(dib + 4);
		height = rd16(dib + 6);
		planes = rd16(dib + 8);
		depth = rd16(dib + 10);
		palette_stride = 3;
	} else if (dib_size >= sizeof(dib)) {
		if (src->read(src, dib + 4, 1, sizeof(dib) - 4) != sizeof(dib) - 4)
			goto done;
		width = (Sint32)rd32(dib + 4);
		height = (Sint32)rd32(dib + 8);
		planes = rd16(dib + 12);
		depth = rd16(dib + 14);
		compression = rd32(dib + 16);
		colors = rd32(dib + 32);
		palette_stride = 4;
	} else {
		error = "Unsupported BMP header";
		goto done;
	}

	error = "Unsupported BMP dimensions or pixel format";
	if (planes != 1 || width < 1 || width > MAX_SURFACE_DIMENSION ||
	    height == 0 || height < -MAX_SURFACE_DIMENSION || height > MAX_SURFACE_DIMENSION ||
	    (depth != 1 && depth != 4 && depth != 8 && depth != 16 && depth != 24 && depth != 32))
		goto done;
	top_down = height < 0;
	if (top_down)
		height = -height;
	table_offset = (int)(sizeof(header) + dib_size);
	switch (compression) {
	case BMP_RGB:
		if (depth == 16) {
			masks[0] = 0x7c00;
			masks[1] = 0x03e0;
			masks[2] = 0x001f;
		}
		break;
	case BMP_RLE8:
	case BMP_RLE4:
		if (top_down || depth != (compression == BMP_RLE8 ? 8 : 4))
			goto done;
		break;
	case BMP_BITFIELDS:
	case BMP_ALPHA_BITFIELDS: {
		Uint8 fields[16];
		int size = compression == BMP_ALPHA_BITFIELDS || dib_size >= 56 ? 16 : 12;
		if ((depth != 16 && depth != 32) ||
		    (dib_size != sizeof(dib) && dib_size < sizeof(dib) + size) ||
		    pixel_offset < sizeof(header) + sizeof(dib) + size ||
		    src->read(src, fields, 1, size) != size)
			goto done;
		for (int i = 0; i < size / 4; i++)
			masks[i] = rd32(fields + i * 4);
		if (dib_size == sizeof(dib))
			table_offset += size;
		break;
	}
	default:
		error = "Unsupported BMP compression";
		goto done;
	}

	if (depth <= 8) {
		unsigned max_colors = 1u << depth;
		if (colors == 0)
			colors = max_colors;
		error = "Invalid BMP palette";
		if (colors > max_colors || colors * palette_stride > pixel_offset - table_offset)
			goto done;
	} else {
		error = "Invalid BMP color masks";
		if (!bmp_set_channels(channels, masks, depth))
			goto done;
	}

	error = "Out of memory loading BMP";
	/* Keep indexed images indexed. Normalize direct color to the shim's 32-bit layout. */
	surface = SDL_CreateRGBSurface(0, width, height, depth <= 8 ? 8 : 32, 0, 0, 0, 0);
	if (!surface)
		goto done;
	if (depth <= 8) {
		error = "Truncated BMP palette";
		if (src->seek(src, start + table_offset, SEEK_SET) != start + table_offset)
			goto done;
		SDL_Palette *palette = surface->format->palette;
		palette->ncolors = (int)colors;
		for (unsigned i = 0; i < colors; i++) {
			Uint8 entry[4];
			if (src->read(src, entry, 1, palette_stride) != palette_stride)
				goto done;
			palette->colors[i] = (SDL_Color){entry[2], entry[1], entry[0], 0};
		}
	}
	int pixel_start = start + (int)pixel_offset;
	error = "Invalid or truncated BMP pixel data";
	if (src->seek(src, pixel_start, SEEK_SET) != pixel_start)
		goto done;
	if (compression == BMP_RLE8 || compression == BMP_RLE4) {
		if (bmp_read_rle(src, surface, depth, colors))
			error = NULL;
		goto done;
	}
	stride = ((width * depth + 31) / 32) * 4;
	row = malloc((size_t)stride);
	if (!row) {
		error = "Out of memory loading BMP";
		goto done;
	}
	for (int y = 0; y < height; y++) {
		int dst_y = top_down ? y : height - 1 - y;
		Uint8 *dst = (Uint8 *)surface->pixels + (size_t)dst_y * surface->pitch;
		if (src->read(src, row, 1, stride) != stride)
			goto done;
		if (depth <= 8) {
			for (int x = 0; x < width; x++) {
				unsigned index = bmp_index(row, x, depth);
				if (index >= colors)
					goto done;
				dst[x] = (Uint8)index;
			}
		} else {
			for (int x = 0; x < width; x++) {
				const Uint8 *p = row + x * (depth / 8);
				Uint32 pixel = depth == 32 ? rd32(p) : (Uint32)rd16(p);
				if (depth == 24)
					pixel |= (Uint32)p[2] << 16;
				Uint32 alpha = channels[3].mask ? bmp_channel(pixel, &channels[3]) : 255;
				((Uint32 *)dst)[x] = (alpha << 24) | (bmp_channel(pixel, &channels[0]) << 16)
					| (bmp_channel(pixel, &channels[1]) << 8) | bmp_channel(pixel, &channels[2]);
			}
		}
	}
	error = NULL;

done:
	free(row);
	if (freesrc && src && src->close)
		src->close(src);
	else if (error && start >= 0)
		src->seek(src, start, SEEK_SET);
	if (error) {
		SDL_FreeSurface(surface);
		set_err(error);
		return NULL;
	}
	return surface;
}

static int rw_file_seek(SDL_RWops *context, int offset, int whence) {
	FILE *file = context->hidden.file;
	long pos;
	if (fseek(file, offset, whence) != 0 || (pos = ftell(file)) < 0 || pos > INT_MAX) {
		set_err("Could not seek in file stream");
		return -1;
	}
	return (int)pos;
}

static int rw_file_read(SDL_RWops *context, void *ptr, int size, int count) {
	if (size <= 0 || count <= 0)
		return 0;
	return (int)fread(ptr, (size_t)size, (size_t)count, context->hidden.file);
}

static int rw_file_write(SDL_RWops *context, const void *ptr, int size, int count) {
	if (size <= 0 || count <= 0)
		return 0;
	return (int)fwrite(ptr, (size_t)size, (size_t)count, context->hidden.file);
}

static int rw_file_close(SDL_RWops *context) {
	int result = fclose(context->hidden.file);
	SDL_FreeRW(context);
	if (result != 0)
		set_err("Could not close file stream");
	return result;
}

SDL_RWops *SDL_RWFromFile(const char *file, const char *mode) {
	SDL_RWops *rw;
	FILE *handle;
	if (!file || !file[0] || !mode || !mode[0]) {
		set_err("Invalid file name or open mode");
		return NULL;
	}
	handle = fopen(file, mode);
	if (!handle) {
		set_err(strerror(errno));
		return NULL;
	}
	rw = calloc(1, sizeof(*rw));
	if (!rw) {
		fclose(handle);
		set_err("Out of memory opening file stream");
		return NULL;
	}
	rw->seek = rw_file_seek;
	rw->read = rw_file_read;
	rw->write = rw_file_write;
	rw->close = rw_file_close;
	rw->hidden.file = handle;
	return rw;
}

static int rw_mem_seek(SDL_RWops *context, int offset, int whence) {
	Uint8 *base = context->hidden.mem.base;
	int64_t size = context->hidden.mem.stop - base;
	int64_t pos = offset;
	switch (whence) {
	case SEEK_SET: break;
	case SEEK_CUR: pos += context->hidden.mem.here - base; break;
	case SEEK_END: pos += size; break;
	default:
		set_err("Invalid seek origin");
		return -1;
	}
	if (pos < 0)
		pos = 0;
	if (pos > size)
		pos = size;
	context->hidden.mem.here = base + pos;
	return (int)pos;
}

static int rw_mem_count(SDL_RWops *context, int size, int count) {
	if (size <= 0 || count <= 0)
		return 0;
	int available = (int)(context->hidden.mem.stop - context->hidden.mem.here) / size;
	return count < available ? count : available;
}

static int rw_mem_read(SDL_RWops *context, void *ptr, int size, int count) {
	int copied = rw_mem_count(context, size, count);
	if (copied > 0) {
		memcpy(ptr, context->hidden.mem.here, (size_t)copied * size);
		context->hidden.mem.here += copied * size;
	}
	return copied;
}

static int rw_mem_write(SDL_RWops *context, const void *ptr, int size, int count) {
	int copied = rw_mem_count(context, size, count);
	if (copied > 0) {
		memcpy(context->hidden.mem.here, ptr, (size_t)copied * size);
		context->hidden.mem.here += copied * size;
	}
	return copied;
}

static int rw_mem_close(SDL_RWops *context) {
	SDL_FreeRW(context);
	return 0;
}

SDL_RWops *SDL_RWFromMem(void *mem, int size) {
	SDL_RWops *rw;
	if (!mem || size < 0)
		return NULL;
	rw = calloc(1, sizeof(*rw));
	if (!rw)
		return NULL;
	rw->hidden.mem.base = mem;
	rw->hidden.mem.here = mem;
	rw->hidden.mem.stop = (Uint8 *)mem + size;
	rw->seek = rw_mem_seek;
	rw->read = rw_mem_read;
	rw->write = rw_mem_write;
	rw->close = rw_mem_close;
	return rw;
}

void SDL_FreeRW(SDL_RWops *area) { free(area); }

int SDL_PushEvent(SDL_Event *event) {
	if (!event || ev_count >= (int)(sizeof(evq) / sizeof(evq[0])))
		return -1;
	evq[ev_tail] = *event;
	ev_tail = (ev_tail + 1) % (int)(sizeof(evq) / sizeof(evq[0]));
	ev_count++;
	return 0;
}

int SDL_PollEvent(SDL_Event *event) {
	if (!event || ev_count <= 0)
		return 0;
	*event = evq[ev_head];
	ev_head = (ev_head + 1) % (int)(sizeof(evq) / sizeof(evq[0]));
	ev_count--;
	return 1;
}

int SDL_NumJoysticks(void) { return 0; }
SDL_Joystick *SDL_JoystickOpen(int index) {
	(void)index;
	return NULL;
}
void SDL_JoystickClose(SDL_Joystick *joystick) { (void)joystick; }
const char *SDL_JoystickName(int index) {
	(void)index;
	return "";
}
int SDL_JoystickNumButtons(SDL_Joystick *joystick) {
	(void)joystick;
	return 0;
}
int SDL_JoystickNumAxes(SDL_Joystick *joystick) {
	(void)joystick;
	return 0;
}
int SDL_JoystickNumHats(SDL_Joystick *joystick) {
	(void)joystick;
	return 0;
}
Uint8 SDL_JoystickGetButton(SDL_Joystick *joystick, int button) {
	(void)joystick;
	(void)button;
	return 0;
}
Sint16 SDL_JoystickGetAxis(SDL_Joystick *joystick, int axis) {
	(void)joystick;
	(void)axis;
	return 0;
}
Uint8 SDL_JoystickGetHat(SDL_Joystick *joystick, int hat) {
	(void)joystick;
	(void)hat;
	return SDL_HAT_CENTERED;
}

/* Mixer. WAV and raw PCM become 16-bit stereo at MIX_RATE. freqEffect in
   divsound.c then pitches that buffer, the same way SDL_mixer did. */

struct Mix_Music {
	Mix_Chunk *pcm;
#ifdef HAVE_LIBOPENMPT
	openmpt_module *module;
#endif
};

static const char *mix_err = "";
static int music_volume = 128;
static int music_init_flags;
static Mix_Music *playing_music;
static int audio_open;
static Mix_Channel_Finished_t finished_cb;

typedef struct {
	Mix_Chunk *chunk;
	int playing;
	Uint32 position;
	int loops;
	/* A zero limit means the sample or its loop count controls playback. */
	uint64_t frames_left;
	unsigned generation;
	int volume;
	int left, right;
	Mix_EffectFunc_t effect;
	Mix_EffectDone_t done;
	void *udata;
} MixChan;

static MixChan mix_ch[MIX_CH];
static MixChan music_pcm;

const char *Mix_GetError(void) { return mix_err; }

int Mix_Init(int flags) {
#ifdef HAVE_LIBOPENMPT
	music_init_flags |= flags & MIX_INIT_MOD;
#endif
	if (flags & ~music_init_flags)
		mix_err = "Requested music decoder is unavailable";
	return music_init_flags;
}

static const SDL_version mix_ver = {1, 2, 12};
const SDL_version *Mix_Linked_Version(void) { return &mix_ver; }

int Mix_OpenAudio(int frequency, Uint16 format, int channels, int chunksize) {
	(void)frequency;
	(void)format;
	(void)channels;
	(void)chunksize;
	audio_open = 1;
	return 0;
}

void Mix_CloseAudio(void) {
	Mix_HaltMusic();
	audio_open = 0;
}

void Mix_Quit(void) {
	music_init_flags = 0;
}

int Mix_VolumeMusic(int volume) {
	int previous = music_volume;
	if (volume >= 0)
		music_volume = volume > 128 ? 128 : volume;
	return previous;
}

int Mix_AllocateChannels(int numchans) {
	(void)numchans;
	return MIX_CH;
}

static Mix_Chunk *wav_to_chunk(const Uint8 *p, int len) {
	const Uint8 *fmt = NULL, *data = NULL;
	int fmt_sz = 0, data_sz = 0, pos;
	int format, channels, bits, src_frames, out_frames, i, ch;
	Uint32 rate;
	int64_t resampled_frames;
	int16_t *src, *out;
	Mix_Chunk *chunk;
	double step;
	if (!p || len < 44)
		return NULL;
	if (memcmp(p, "RIFF", 4) != 0 || memcmp(p + 8, "WAVE", 4) != 0)
		return NULL;
	pos = 12;
	while (len - pos >= 8) {
		Uint32 declared_size = rd32(p + pos + 4);
		const Uint8 *id = p + pos;
		pos += 8;
		int sz = declared_size > (Uint32)(len - pos) ? len - pos : (int)declared_size;
		if (memcmp(id, "fmt ", 4) == 0) {
			fmt = p + pos;
			fmt_sz = sz;
		} else if (memcmp(id, "data", 4) == 0) {
			data = p + pos;
			data_sz = sz;
		}
		pos += sz;
		if ((sz & 1) && pos < len)
			pos++;
	}
	if (!fmt || fmt_sz < 16 || !data || data_sz <= 0)
		return NULL;
	format = rd16(fmt);
	channels = rd16(fmt + 2);
	rate = rd32(fmt + 4);
	bits = rd16(fmt + 14);
	if (format != 1 || channels < 1 || channels > 2 || (bits != 8 && bits != 16) || rate < 1000)
		return NULL;
	src_frames = data_sz / (channels * (bits / 8));
	if (src_frames < 1)
		return NULL;
	resampled_frames = (int64_t)src_frames * MIX_RATE / rate;
	if (resampled_frames > UINT32_MAX / 4)
		return NULL;
	out_frames = resampled_frames > 0 ? (int)resampled_frames : 1;
	src = (int16_t *)malloc((size_t)src_frames * channels * sizeof(int16_t));
	if (!src)
		return NULL;
	if (bits == 8) {
		for (i = 0; i < src_frames * channels; i++)
			src[i] = (int16_t)(((int)data[i] - 128) * 256);
	} else {
		for (i = 0; i < src_frames * channels; i++)
			src[i] = (int16_t)rd16(data + i * 2);
	}
	out = (int16_t *)malloc((size_t)out_frames * 2 * sizeof(int16_t));
	if (!out) {
		free(src);
		return NULL;
	}
	step = (double)rate / (double)MIX_RATE;
	for (i = 0; i < out_frames; i++) {
		double posd = i * step;
		int i0 = (int)posd;
		int i1 = i0 + 1;
		double frac = posd - i0;
		if (i0 >= src_frames)
			i0 = src_frames - 1;
		if (i1 >= src_frames)
			i1 = src_frames - 1;
		for (ch = 0; ch < 2; ch++) {
			int sc = ch < channels ? ch : 0;
			int s0 = src[i0 * channels + sc];
			int s1 = src[i1 * channels + sc];
			out[i * 2 + ch] = (int16_t)(s0 + (int)((s1 - s0) * frac));
		}
	}
	free(src);
	chunk = (Mix_Chunk *)calloc(1, sizeof(*chunk));
	if (!chunk) {
		free(out);
		return NULL;
	}
	chunk->allocated = 1;
	chunk->abuf = (Uint8 *)out;
	chunk->alen = (Uint32)out_frames * 4;
	chunk->volume = 128;
	return chunk;
}

/* Save a copy only for streams that cannot expose their bytes directly. */
static const Uint8 *rw_audio_data(SDL_RWops *src, int *size, Uint8 **owned) {
	if (!src || !src->read)
		return NULL;
	if (src->read == rw_mem_read) {
		*size = (int)(src->hidden.mem.stop - src->hidden.mem.here);
		return src->hidden.mem.here;
	}
	if (!src->seek)
		return NULL;
	int start = src->seek(src, 0, SEEK_CUR);
	if (start < 0)
		return NULL;
	int end = src->seek(src, 0, SEEK_END);
	if (src->seek(src, start, SEEK_SET) != start || end <= start)
		return NULL;
	*size = end - start;
	*owned = malloc((size_t)*size);
	if (!*owned || src->read(src, *owned, 1, *size) != *size)
		return NULL;
	return *owned;
}

Mix_Chunk *Mix_LoadWAV_RW(SDL_RWops *src, int freesrc) {
	Uint8 *owned = NULL;
	int size = 0;
	const Uint8 *data = rw_audio_data(src, &size, &owned);
	Mix_Chunk *chunk = wav_to_chunk(data, size);
	free(owned);
	if (freesrc && src && src->close)
		src->close(src);
	if (!chunk)
		mix_err = "not a PCM wav";
	return chunk;
}

static void halt_one(int i) {
	Mix_EffectDone_t done;
	void *udata;
	if (i < 0 || i >= MIX_CH || !mix_ch[i].playing)
		return;
	mix_ch[i].playing = 0;
	done = mix_ch[i].done;
	udata = mix_ch[i].udata;
	mix_ch[i].effect = NULL;
	mix_ch[i].done = NULL;
	mix_ch[i].chunk = NULL;
	if (done)
		done(i, udata);
	if (finished_cb)
		finished_cb(i);
}

void Mix_FreeChunk(Mix_Chunk *chunk) {
	if (!chunk)
		return;
	for (int i = 0; i < MIX_CH; i++) {
		if (mix_ch[i].chunk == chunk)
			halt_one(i);
	}
	if (chunk->allocated)
		free(chunk->abuf);
	free(chunk);
}

int Mix_PlayChannelTimed(int channel, Mix_Chunk *chunk, int loops, int ticks) {
	if (!chunk || !chunk->abuf || chunk->alen < 4) {
		mix_err = "Invalid audio chunk";
		return -1;
	}
	if (channel == -1) {
		for (int i = 0; i < MIX_CH; i++) {
			if (!mix_ch[i].playing) {
				channel = i;
				break;
			}
		}
	}
	if (channel < 0 || channel >= MIX_CH) {
		mix_err = "No valid mixer channel available";
		return -1;
	}
	halt_one(channel);
	MixChan *voice = &mix_ch[channel];
	*voice = (MixChan) {
		.chunk = chunk,
		.playing = 1,
		.loops = loops,
		.frames_left = ticks > 0 ? ((uint64_t)ticks * MIX_RATE + 999) / 1000 : 0,
		.generation = voice->generation + 1,
		.volume = 128,
		.left = 255,
		.right = 255,
	};
	return channel;
}

int Mix_PlayChannel(int channel, Mix_Chunk *chunk, int loops) {
	return Mix_PlayChannelTimed(channel, chunk, loops, -1);
}

int Mix_Playing(int channel) {
	int i, n;
	if (channel >= 0 && channel < MIX_CH)
		return mix_ch[channel].playing ? 1 : 0;
	n = 0;
	for (i = 0; i < MIX_CH; i++)
		n += mix_ch[i].playing ? 1 : 0;
	return n;
}

int Mix_HaltChannel(int channel) {
	int i;
	if (channel < 0) {
		for (i = 0; i < MIX_CH; i++)
			halt_one(i);
		return 0;
	}
	halt_one(channel);
	return 0;
}

int Mix_Volume(int channel, int volume) {
	int prev, i;
	if (volume > 128)
		volume = 128;
	if (channel < 0) {
		prev = mix_ch[0].volume;
		if (volume >= 0) {
			for (i = 0; i < MIX_CH; i++)
				mix_ch[i].volume = volume;
		}
		return prev;
	}
	if (channel >= MIX_CH)
		return 0;
	prev = mix_ch[channel].volume;
	if (volume >= 0)
		mix_ch[channel].volume = volume;
	return prev;
}

int Mix_SetPanning(int channel, Uint8 left, Uint8 right) {
	if (channel < 0 || channel >= MIX_CH)
		return 0;
	mix_ch[channel].left = left;
	mix_ch[channel].right = right;
	return 1;
}

int Mix_RegisterEffect(int chan, Mix_EffectFunc_t f, Mix_EffectDone_t d, void *arg) {
	if (chan < 0 || chan >= MIX_CH)
		return 0;
	mix_ch[chan].effect = f;
	mix_ch[chan].done = d;
	mix_ch[chan].udata = arg;
	return 1;
}

int Mix_UnregisterAllEffects(int channel) {
	if (channel < 0 || channel >= MIX_CH)
		return 0;
	mix_ch[channel].effect = NULL;
	mix_ch[channel].done = NULL;
	mix_ch[channel].udata = NULL;
	return 1;
}

void Mix_ChannelFinished(Mix_Channel_Finished_t channel_finished) {
	finished_cb = channel_finished;
}

Mix_Music *Mix_LoadMUS_RW(SDL_RWops *src) {
	int size = 0;
	Uint8 *owned = NULL;
	const Uint8 *data = rw_audio_data(src, &size, &owned);
	Mix_Music *music = NULL;
	if (!data || size == 0) {
		mix_err = "Could not read music stream";
		goto done;
	}

	music = calloc(1, sizeof(*music));
	if (!music) {
		mix_err = "Out of memory loading music";
		goto done;
	}

	if (size >= 12 && memcmp(data, "RIFF", 4) == 0 && memcmp(data + 8, "WAVE", 4) == 0) {
		music->pcm = wav_to_chunk(data, size);
		if (music->pcm)
			goto done;
		mix_err = "Unsupported or invalid PCM WAV music";
	} else {
#ifdef HAVE_LIBOPENMPT
		music->module = openmpt_module_create_from_memory2(data, (size_t)size,
			openmpt_log_func_silent, NULL, NULL, NULL, NULL, NULL, NULL);
		if (music->module)
			goto done;
		mix_err = "Unsupported or invalid tracker module";
#else
		mix_err = "Tracker music requires a build with libopenmpt";
#endif
	}
	free(music);
	music = NULL;
done:
	free(owned);
	return music;
}

void Mix_FreeMusic(Mix_Music *music) {
	if (!music)
		return;
	if (playing_music == music)
		Mix_HaltMusic();
#ifdef HAVE_LIBOPENMPT
	if (music->module)
		openmpt_module_destroy(music->module);
#endif
	Mix_FreeChunk(music->pcm);
	free(music);
}

int Mix_PlayMusic(Mix_Music *music, int loops) {
	if (!music || !audio_open) {
		mix_err = music ? "Audio is not open" : "Invalid music object";
		return -1;
	}
	if (loops < 0)
		loops = -1;
#ifdef HAVE_LIBOPENMPT
	if (music->module) {
		openmpt_module_set_position_seconds(music->module, 0.0);
		if (!openmpt_module_set_repeat_count(music->module, loops)) {
			mix_err = "Could not set tracker repeat count";
			return -1;
		}
	}
#endif
	music_pcm = (MixChan){.chunk = music->pcm, .loops = loops};
	playing_music = music;
	return 0;
}

int Mix_HaltMusic(void) {
	playing_music = NULL;
	music_pcm = (MixChan){0};
	return 0;
}

int Mix_PlayingMusic(void) {
	return playing_music != NULL;
}

static int read_channel(MixChan *voice, int16_t *dst, int frames) {
	Uint32 chunk_frames = voice->chunk->alen / 4;
	int copied = 0;
	while (copied < frames) {
		Uint32 available = chunk_frames - voice->position;
		int count = frames - copied;
		if ((Uint32)count > available)
			count = (int)available;
		memcpy(dst + copied * 2, voice->chunk->abuf + voice->position * 4, (size_t)count * 4);
		copied += count;
		voice->position += count;
		if (voice->position == chunk_frames) {
			if (voice->loops == 0)
				break;
			if (voice->loops > 0)
				voice->loops--;
			voice->position = 0;
		}
	}
	return copied;
}

static int read_music(int16_t *dst, int frames) {
	if (!playing_music)
		return 0;
#ifdef HAVE_LIBOPENMPT
	if (playing_music->module) {
		int count = (int)openmpt_module_read_interleaved_stereo(
			playing_music->module, MIX_RATE, (size_t)frames, dst);
		if (count < frames)
			Mix_HaltMusic();
		return count;
	}
#endif
	int count = read_channel(&music_pcm, dst, frames);
	if (music_pcm.position == music_pcm.chunk->alen / 4)
		Mix_HaltMusic();
	return count;
}

static void mix_n(int16_t *dst, int frames) {
	int32_t acc[MIX_CHUNK * 2];
	int16_t tmp[MIX_CHUNK * 2];
	int i, s, nch;
	nch = frames * 2;
	memset(acc, 0, (size_t)nch * sizeof(acc[0]));
	int music_frames = read_music(tmp, frames);
	for (s = 0; s < music_frames * 2; s++)
		acc[s] = (int32_t)tmp[s] * music_volume / 128;
	for (i = 0; i < MIX_CH; i++) {
		MixChan *voice = &mix_ch[i];
		int count = frames;
		int finished = 0;
		if (!voice->playing)
			continue;
		if (voice->frames_left > 0) {
			if ((uint64_t)count >= voice->frames_left) {
				count = (int)voice->frames_left;
				finished = 1;
			}
			voice->frames_left -= count;
		}
		count = read_channel(voice, tmp, count);
		finished |= voice->position == voice->chunk->alen / 4;

		unsigned generation = voice->generation;
		int vol = voice->volume * voice->chunk->volume / 128;
		int left = voice->left;
		int right = voice->right;
		if (voice->effect)
			voice->effect(i, tmp, count * 4, voice->udata);
		for (s = 0; s < count * 2; s++) {
			int pan = (s & 1) ? right : left;
			acc[s] += (int32_t)tmp[s] * vol * pan / (128 * 255);
		}
		if (finished && generation == voice->generation)
			halt_one(i);
	}
	for (s = 0; s < nch; s++) {
		int32_t v = acc[s];
		if (v > 32767)
			v = 32767;
		if (v < -32768)
			v = -32768;
		dst[s] = (int16_t)v;
	}
}

void div_lr_mix_audio(int16_t *dst, int frames) {
	if (!dst || frames <= 0)
		return;
	memset(dst, 0, (size_t)frames * 2 * sizeof(int16_t));
	if (!audio_open)
		return;
	while (frames > 0) {
		int n = frames > MIX_CHUNK ? MIX_CHUNK : frames;
		mix_n(dst, n);
		dst += n * 2;
		frames -= n;
	}
}

int SDL_UpperBlit(
    SDL_Surface *src,
    SDL_Rect *srcrect,
    SDL_Surface *dst,
    SDL_Rect *dstrect
)
{
    return SDL_BlitSurface(src, srcrect, dst, dstrect);
}
