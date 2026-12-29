
//════════════════════════════════════════════════════════════════════════════
// Code of the internal functions
//════════════════════════════════════════════════════════════════════════════

#include "inter.h"
#include "divsound.h"
#include "cdrom.h"
#include "net.h"
#include "unzip.h"
#ifdef LIBRETRO
#include "div_lr.h"
#endif
#ifdef DIVDLL
#include "divdll.h"
#endif

// file prototypes

void _signal(void);
void _key(void);
void load_pal(void);
void load_fpg(void);
void stop_scroll(void);
void start_scroll(void);
void get_id(void);
void get_disx(void);
void get_disy(void);
void get_dist(void);
void get_angle(void);
void load_fnt(void); 
void load_fpg(void); 
void fade(void); 
void __write(void); 
void write_int(void); 
void delete_text(void); 
void unload_fpg(void);
void move_text(void); 
void define_region(void); 
void divrandom(void); 
void _xput(void); 
void _put(void); 
void put_screen(void); 
void map_xput(void); 
void map_put(void); 
void put_pixel(void); 
void get_pixel(void); 
void map_put_pixel(void); 
void map_get_pixel(void); 
void get_point(void); 
void clear_screen(void); 
void save(void); 
void load(void); 
void set_mode(void); 
void load_pcm(void); 
void unload_pcm(void); 
void _sound(void); 
void stop_sound(void); 
void change_sound(void); 
void set_fps(void); 
void start_fli(void); 
void frame_end(void); 
void frame_fli(void); 
void end_fli(void); 
void reset_fli(void); 
void _system(void); 
void fget_dist(void); 
void get_dist(void); 
void fget_angle(void); 
void get_angle(void); 
void refresh_scroll(void); 
void _play_cd(void); 
void _stop_cd(void); 
void _is_playing_cd(void); 
void start_mode7(void); 
void stop_mode7(void); 
void advance(void); 
void _abs(void); 
void fade_off(void); 
void fade_on(void); 
void rand_seed(void); 
void _sqrt(void); 
void _pow(void); 
void map_block_copy(void); 
void _move_scroll(void); 
void near_angle(void); 
void let_me_alone(void); 
void _exit_dos(void); 
void roll_palette(void); 
void get_real_point(void); 
void get_joy_button(void); 
void get_joy_position(void); 
void convert_palette(void); 
void load_map(void); 
void reset_sound(void); 
void unload_map(void); 
void unload_fnt(void); 
void set_volume(void); 


void signal_tree(int p, int s);
void kill_invisible(void);
int joy_position(int axis);

// sound prototypes
int LoadSound(char *ptr, long Len, int Loop);
int DivPlaySound(int n, int m, int o);
int UnloadSound(int n);
int StopSound(int n);
int ChangeSound(int n, int m, int o);


void read_mouse(void);
void path_find(void);
void path_line(void);
void path_free(void);

//════════════════════════════════════════════════════════════════════════════
// Main switch
//════════════════════════════════════════════════════════════════════════════

void function(void) {
//	printf("calling func %s at: %d %d\n",fname[mem[ip]],ip-1, mem[ip]);
  switch(v_function=mem[ip++]) {
    case 0: _signal(); break;
    case 1: _key(); break;
    case 2: load_pal(); break;
    case 3: load_fpg(); break;
    case 4: start_scroll(); break;
    case 5: stop_scroll(); break;
    case 6: out_region(); break;
    case 7: graphic_info(); break;
    case 8: collision(); break;
    case 9: get_id(); break;
    case 10: get_disx(); break;
    case 11: get_disy(); break;
    case 12: get_angle(); break;
    case 13: get_dist(); break;
    case 14: fade(); break;
    case 15: load_fnt(); break;
    case 16: __write(); break;
    case 17: write_int(); break;
    case 18: delete_text(); break;
    case 19: move_text(); break;
    case 20: unload_fpg(); break;
    case 21: divrandom(); break;
    case 22: define_region(); break;
    case 23: _xput(); break;
    case 24: _put(); break;
    case 25: put_screen(); break;
    case 26: map_xput(); break;
    case 27: map_put(); break;
    case 28: put_pixel(); break;
    case 29: get_pixel(); break;
    case 30: map_put_pixel(); break;
    case 31: map_get_pixel(); break;
    case 32: get_point(); break;
    case 33: clear_screen(); break;
    case 34: save(); break;
    case 35: load(); break;
    case 36: set_mode(); break;
    case 37: load_pcm(); break;
    case 38: unload_pcm(); break;
    case 39: _sound(); break;
    case 40: stop_sound(); break;
    case 41: change_sound(); break;
    case 42: set_fps(); break;
    case 43: start_fli(); break;
    case 44: frame_fli(); break;
    case 45: end_fli(); break;
    case 46: reset_fli(); break;
    case 47: _system(); break;
    case 48: refresh_scroll(); break;
    case 49: fget_dist(); break;
    case 50: fget_angle(); break;
    case 51: _play_cd(); break;
    case 52: _stop_cd(); break;
    case 53: _is_playing_cd(); break;
    case 54: start_mode7(); break;
    case 55: stop_mode7(); break;
    case 56: advance(); break;
    case 57: _abs(); break;
    case 58: fade_on(); break;
    case 59: fade_off(); break;
    case 60: rand_seed(); break;
    case 61: _sqrt(); break;
    case 62: _pow(); break;
    case 63: map_block_copy(); break;
    case 64: _move_scroll(); break;
    case 65: near_angle(); break;
    case 66: let_me_alone(); break;
    case 67: _exit_dos(); break;
    case 68: roll_palette(); break;
    case 69: get_real_point(); break;
    case 70: get_joy_button(); break;
    case 71: get_joy_position(); break;
    case 72: convert_palette(); break;
    case 73: load_map(); break;
    case 74: reset_sound(); break;
    case 75: unload_map(); break;
    case 76: unload_fnt(); break;
    case 77: set_volume(); break;
#ifdef NOTYET
    case 78: set_color(); break;
#ifdef NETLIB
    case 79: _net_init_ipx(); break;
    case 80: _net_init_modem(); break;
    case 81: _net_init_serial(); break;
    case 82: _net_send(); break;
    case 83: _net_assign(); break;
#endif
    case 84: path_find(); break;
    case 85: path_line(); break;
    case 86: path_free(); break;
    case 87: new_map(); break;
#endif
    /* NOTE when adding a function, also add it to the fname list in i.cpp, ltobj, add.prg and help */
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Signal(process,signal)
//════════════════════════════════════════════════════════════════════════════

static int n_clock=0, o_clock=0;

int get_clock(void) {
/*	n_clock=SDL_GetTicks()/10;
	clock_ticks+=(n_clock-o_clock);
	o_clock=n_clock;
	*/
	clock_ticks=SDL_GetTicks()/10;
	return clock_ticks;
	
}

void _signal(void) {
  int i;
  bp=opstack[sp-1];
  if ((bp&1) && bp>=id_init && bp<=id_end && bp==mem[bp]) {
    if (mem[bp+_Status])
      if (opstack[sp]<100) mem[bp+_Status]=opstack[sp--]+1;
      else {
        mem[bp+_Status]=opstack[sp--]-99;
        if (mem[bp+_Son]) signal_tree(mem[bp+_Son],opstack[sp+1]-99);
      }
    else opstack[--sp]=0; // Returns the process, or 0 if it was dead
  } else {
    for (i=id_start; i<=id_end; i+=iloc_len)
      if (mem[i+_Status] && mem[i+_Block]==bp) {
        if (opstack[sp]<100) mem[i+_Status]=opstack[sp]+1;
        else {
          mem[i+_Status]=opstack[sp]-99;
          if (mem[i+_Son]) signal_tree(mem[i+_Son],opstack[sp]-99);
        }
      }
    opstack[--sp]=0;
  }

}

void signal_tree(int p, int s) {
  do {
    mem[p+_Status]=s;
    if (mem[p+_Son]) signal_tree(mem[p+_Son],s);
    p=mem[p+_BigBro];
  } while (p);
}

//════════════════════════════════════════════════════════════════════════════
//      Key(key)
//════════════════════════════════════════════════════════════════════════════

void _key(void) {
  if (opstack[sp]<=0 || opstack[sp]>=128) { e(e101); return; }
//  printf("Looking for key: %d %d\n",opstack[sp],key(opstack[sp]));
  opstack[sp]=kbdFLAGS[opstack[sp]];
}

//════════════════════════════════════════════════════════════════════════════
//  Function to locate and open a file (pal,fpg,fnt,...)
//  This function must follow the same algorithm in F.CPP and DIVC.CPP
//════════════════════════════════════════════════════════════════════════════

char full[_MAX_PATH+1];

FILE * div_open_file(byte * file) {
  FILE * f;
  char drive[_MAX_DRIVE+1];
  char dir[_MAX_DIR+1];
  char fname[_MAX_FNAME+1];
  char ext[_MAX_EXT+1];
#ifndef DOS
//printf("trying to load [%s]\n",file);
if(strlen((char *)file)==0) return NULL;
char *ff = (char *)file;

while (*ff!=0) {
	if(*ff =='\\') *ff='/';
	ff++;
}

#endif




//printf("%s\n",full);
  strcpy(full,(char*)file);
//    printf("trying to load %s\n",full);
  if ((f=fopen(full,"rb"))==NULL) {                     // "dir\file.ext"
    if (_fullpath(full,(char*)file,_MAX_PATH)==NULL) return(NULL);
    _splitpath(full,drive,dir,fname,ext);
    if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
    if (strlen(full) && file[0]!='/') strcat(full,"/");
    strcat(full,(char*)file);
    //printf("Trying: %s\n",full);
    if ((f=fopen(full,"rb"))==NULL) {                   // "ext\dir\file.ext"
	strupr(full);
	//printf("Trying: %s\n",full);
    if ((f=fopen(full,"rb"))==NULL) {                   // "ext\dir\file.ext"
		
      strcpy(full,fname);
      strcat(full,ext);
//    printf("Trying: %s\n",full);

      if ((f=fopen(full,"rb"))==NULL) {                 // "file.ext"
strupr(full);
    //printf("Trying: %s\n",full);
      if ((f=fopen(full,"rb"))==NULL) {                 // "file.ext"
strlwr(full);
      if ((f=fopen(full,"rb"))==NULL) {                 // "file.ext"

        if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
        if (strlen(full)) strcat(full,"/");
        strcat(full,fname);
        strcat(full,ext);
    //printf("Trying: %s\n",full);

        if ((f=fopen(full,"rb"))==NULL) {               // "ext\file.ext"
			strlwr(full);
        if ((f=fopen(full,"rb"))==NULL) {               // "ext\file.ext"
//#ifndef PSP
			if(f=memz_open_file(file))
				return f;
//#endif			
				printf("failed %s\n",file);
          
			strcpy(full,"");

          return(NULL);
        } else return(f);
        } else return(f);
        } else return(f);
        } else return(f);
      } else return(f);
    } else return(f);
  } else return(f);
} else return(f);
}

FILE * _open_file(char * file) {
  FILE * f;
  char drive[_MAX_DRIVE+1];
  char dir[_MAX_DIR+1];
  char fname[_MAX_FNAME+1];
  char ext[_MAX_EXT+1];

  strcpy(full,file);
  if ((f=fopen(full,"rb"))==NULL) {                     // "dir\file.ext"
    if (_fullpath(full,file,_MAX_PATH)==NULL) return(NULL);
    _splitpath(full,drive,dir,fname,ext);
    if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
    if (strlen(full) && file[0]!='/') strcat(full,"/");
    strcat(full,file);
    if ((f=fopen(full,"rb"))==NULL) {                   // "ext\dir\file.ext"
      strcpy(full,fname);
      strcat(full,ext);
      if ((f=fopen(full,"rb"))==NULL) {                 // "file.ext"
        if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
        if (strlen(full)) strcat(full,"/");
        strcat(full,fname);
        strcat(full,ext);
        if ((f=fopen(full,"rb"))==NULL) {               // "ext\file.ext"
          strcpy(full,"");
          return(NULL);
        } else return(f);
      } else return(f);
    } else return(f);
  } else return(f);
}


//════════════════════════════════════════════════════════════════════════════
//      Load_pal(file)
//════════════════════════════════════════════════════════════════════════════

int do_fade=0;

void load_pal(void) {
  byte pal[1352];
  int m,offs=8;

  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) {
    opstack[sp]=0; e(e102);
  } else {
    fread(pal,1,1352,io_file); fclose(io_file);
    if (strcmp((char *)pal,"pal\x1a\x0d\x0a"))
      if (strcmp((char *)pal,"fpg\x1a\x0d\x0a"))
        if (strcmp((char *)pal,"fnt\x1a\x0d\x0a"))
          if (strcmp((char *)pal,"map\x1a\x0d\x0a")) { e(e103); return; } else offs=48;
    for (m=0;m<768;m++) if (pal[m+offs]!=palette[m]) break;
    if (m<768) {
      dr=dacout_r; dg=dacout_g; db=dacout_b;
      if (dr<63 || dg<63 || db<63) { do_fade=1; fade_off(); sp--; }
      memcpy(palette,pal+offs,768);
      update_palette();
    } loaded_palette=1;
    opstack[sp]=1;
  }
}

void update_palette(void) {
  byte *p,c0,c1;
  int n;

  if (process_palette!=NULL)
  {
    process_palette();
  }

  memcpy(dac,palette,768);
  init_ghost();
  create_ghost();

  find_color(0,0,0); c0=find_col;
  find_color(63,63,63); c1=find_col;
  p=fonts[0]+1356+sizeof(FNTTABLE)*256;

  for (n=0;n<12288;n++) {
    if (*p==last_c1) {
      *p++=c1; if ((n&7)!=7 && *p!=last_c1) *p=c0;
    } else p++;
  } last_c1=c1;

  set_palette();

  #ifdef DEBUG
  init_colors();
  new_palette=1;
  #endif

  if (do_fade) { do_fade=0; dacout_r=dr; dacout_g=dg; dacout_b=db; fade_on(); sp--; }

}

//════════════════════════════════════════════════════════════════════════════
//      Unload_map(code)
//════════════════════════════════════════════════════════════════════════════

void unload_map(void) {
  if (opstack[sp]<1000 || opstack[sp]>1999) return;
  if (g[0].grf[opstack[sp]]!=0) { free((byte*)(g[0].grf[opstack[sp]]) - MAP_HEADER_OFFSET); g[0].grf[opstack[sp]]=0; }
}

//════════════════════════════════════════════════════════════════════════════
//      Load_map(file) - Returns the graphic code (1000..1999)
//════════════════════════════════════════════════════════════════════════════

void load_map(void) {
  int width,height,npoints,m;
  byte * ptr;
  int old_clock=get_clock();

  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) {
    opstack[sp]=0; e(e143);
  } else {
    fseek(io_file,0,SEEK_END); file_len=ftell(io_file);
    if ((ptr=(byte *)malloc(file_len))!=NULL) {
      fseek(io_file,0,SEEK_SET);
      fread(ptr,1,file_len,io_file);
      fclose(io_file);
      if (strcmp((char *)ptr,"map\x1a\x0d\x0a")) { e(e144); free(ptr); return; }

      if (process_map!=NULL) process_map((char *)ptr,file_len);

      if (!loaded_palette) {
        for (m=0;m<768;m++) if (ptr[m+48]!=palette[m]) break;
        if (m<768) {
          dr=dacout_r; dg=dacout_g; db=dacout_b;
          if (dr<63 || dg<63 || db<63) { do_fade=1; fade_off(); sp--; }
          memcpy(palette,ptr+48,768);
          update_palette();
        } loaded_palette=1;
      }

      width=*(word*)(ptr+8);
      height=*(word*)(ptr+10);
      npoints=*(word*)(ptr+1392);

      ptr += MAP_HEADER_OFFSET;

      *((int*)ptr+13)=width;
      *((int*)ptr+14)=height;
      *((int*)ptr+15)=npoints;

      g[0].grf[next_map_code]=(int*)ptr;

      opstack[sp]=next_map_code++;

    } else { fclose(io_file); opstack[sp]=0; e(e100); }
  } clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      New_map(width,height,center_x,center_y,color) - Returns the code
//      It is unloaded the same way, with unload_map(code)
//════════════════════════════════════════════════════════════════════════════

void new_map(void) {
  int width,height,cx,cy,color;
  byte * ptr;

  color=opstack[sp--]; cy=opstack[sp--]; cx=opstack[sp--];
  height=opstack[sp--]; width=opstack[sp]; opstack[sp]=0;

  if (next_map_code >= 2000) { e(e143); return; }

  // Check width/height/color limits ...

  if (width<1 || height<1 || width>32768 || height>32768) { e(e153); return; }
  if (color<0 || color>255) { e(e154); return; }
  if (cx<0 || cy<0 || cx>=width || cy>=height) { e(e155); return; }

  if ((ptr=(byte *)malloc(MAP_HEADER_OFFSET+64+4+width*height))!=NULL) {
    ptr += MAP_HEADER_OFFSET;
    *((int*)ptr+13)=width; *((int*)ptr+14)=height;
    *((int*)ptr+15)=1; // A control point is defined (the center)
    *((word*)ptr+32)=cx; *((word*)ptr+33)=cy;
    memset(ptr+4+64,color,width*height);
    g[0].grf[next_map_code]=(int*)ptr;
    opstack[sp]=next_map_code++;
  } else e(e100);
}

//════════════════════════════════════════════════════════════════════════════
//      Load_fpg(file) - Returns the file code 0..max_fpgs
//════════════════════════════════════════════════════════════════════════════

void load_fpg(void) {

  int n=0,m;
  int * * lst;
  byte * ptr;
  int old_clock=get_clock();
 int * iptr;
  while (n<max_fpgs) {
    if (g[n].fpg==0) break; n++;
  } if (n==max_fpgs) { opstack[sp]=0; e(e104); return; }

  if (n) {
    if ((lst=(int **)malloc(sizeof(int*)*1000))==NULL) { opstack[sp]=0; e(e100); return; }
  } else lst=g[0].grf;
  memset(lst,0,sizeof(int*)*1000);

  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) {
    opstack[sp]=0; e(e105);
  } else {
    fseek(io_file,0,SEEK_END); file_len=ftell(io_file);
#ifdef __EMSCRIPTEN__ 
//printf("File len: %d\n",file_len);
file_len=1352; // just palette
#endif
    if ((ptr=(byte *)malloc(file_len))!=NULL) {
      g[n].fpg=(int**)ptr;
      fseek(io_file,0,SEEK_SET);
      fread(ptr,1,file_len,io_file); fclose(io_file);

#ifdef STDOUTLOG
	//printf("fpg pointer is %x\n",(int**)ptr);
#endif
      } else { fclose(io_file); opstack[sp]=0; e(e100); return; }
    }
  

  if (strcmp((char *)ptr,"fpg\x1a\x0d\x0a")) { e(e106); free(ptr); return; }

      if (process_fpg!=NULL) process_fpg((char *)ptr,file_len);

      if (!loaded_palette) {
        for (m=0;m<768;m++) if (ptr[m+8]!=palette[m]) break;
        if (m<768) {
          dr=dacout_r; dg=dacout_g; db=dacout_b;
          if (dr<63 || dg<63 || db<63) { do_fade=1; fade_off(); sp--; }
          memcpy(palette,ptr+8,768);
          update_palette();
        } loaded_palette=1;
      }

      g[n].grf=lst; 

#ifdef __EMSCRIPTEN__
// do something different
io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]);
//printf("File pointer: %x\n",io_file);
fseek(io_file,0,SEEK_END); file_len=ftell(io_file);
//printf("File len: %d\n",file_len);

fseek(io_file,1352,SEEK_SET);
	int len_=1;
	int num_=1;
	
while(ftell(io_file)<file_len && len_>0 && num_>0) {
	int pos = ftell(io_file);
	byte *mptr=&ptr[pos];
	fread(&num_,4,1,io_file);
	fread(&len_,4,1,io_file);
//	printf("%d %d %d\n",len_,num_,ftell(io_file));
 	fseek(io_file,-8,SEEK_CUR);
 	mptr = (byte *)malloc(len_);
 	fread(mptr,1,len_,io_file);
 	lst[num_]=iptr=(int *)mptr;
// 	 printf("mem ptr is %x\n",iptr);
// 	  	 if (m!=palcrc) {
//		 adapt(ptr+64+iptr[15]*4, iptr[13]*iptr[14], (byte*)(g[num].fpg)+8,&xlat[0]);
// 	 } 	
}
fclose(io_file);
#else

ptr+=1352; // Fpg header length
      while (ptr<(byte*)g[n].fpg+file_len && *(int*)ptr<1000 && *(int*)ptr>0 ) {
        lst[*(int*)ptr]=(int*)ptr;
        ptr+=*(int*)(ptr+4);
      }

#endif
      
opstack[sp]=n;
clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Start_scroll(snum,file,graph1,graph2,region,flags)
//════════════════════════════════════════════════════════════════════════════

void set_scroll(int plane,int x,int y);

void start_scroll(void) {

  int file,graph1,graph2,reg,s;
  int *ptr1,*ptr2,mf;

  mf=opstack[sp--]; reg=opstack[sp--];
  graph2=opstack[sp--]; graph1=opstack[sp--];
  file=opstack[sp--]; snum=opstack[sp]; opstack[sp]=0;
//printf("Start scroll: %d %d %d %d %d %d\n",snum,file,graph1,graph2,reg,mf);
  if (snum<0||snum>9) { e(e107); return; }

  iscroll[snum].map_flags=mf;

  if (iscroll[snum].on) { opstack[sp]=snum; stop_scroll(); }

  if (reg>=0 && reg<max_region) {
    iscroll[snum].x=region[reg].x0; iscroll[snum].y=region[reg].y0;
    iscroll[snum].w=region[reg].x1-region[reg].x0;
    iscroll[snum].h=region[reg].y1-region[reg].y0;
  } else { e(e108); return; }

  if (iscroll[snum].w==0 || iscroll[snum].h==0) { e(e146); return; }

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph1<0 || graph1>=max_grf) { e(e110); return; }
  if (graph2<0 || graph2>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  ptr1=g[file].grf[graph1]; ptr2=g[file].grf[graph2];
  if (ptr1==NULL && ptr2==NULL) { e(e112); return; }
  if (ptr1==NULL) { ptr1=ptr2; ptr2=NULL; }

  if (ptr2==NULL) s=1; else s=2; // Scroll type, normal(1) or parallax(2)

  iscroll[snum].map1_width=ptr1[13]; iscroll[snum].map1_height=ptr1[14]; iscroll[snum].map1=(byte*)ptr1+64+ptr1[15]*4;
  if (iscroll[snum].w>iscroll[snum].map1_width) iscroll[snum].map_flags|=1;
  if (iscroll[snum].h>iscroll[snum].map1_height) iscroll[snum].map_flags|=2;
  if (ptr1[15]==0) { iscroll[snum].map1_x=0; iscroll[snum].map1_y=0; }
  else { iscroll[snum].map1_x=*((word*)ptr1+32); iscroll[snum].map1_y=*((word*)ptr1+33); }
  if ((iscroll[snum]._scr1=(byte*)malloc(iscroll[snum].w*(iscroll[snum].h+1)))==NULL) { e(e100); return; }
  if ((iscroll[snum].fast=(tfast*)malloc(iscroll[snum].h*sizeof(tfast)))==NULL) { e(e100); return; }
  iscroll[snum].scr1=iscroll[snum]._scr1; iscroll[snum].block1=iscroll[snum].h;
  iscroll[snum].on=s; set_scroll(0,iscroll[snum].map1_x,iscroll[snum].map1_y);
  iscroll[snum].on=0; // If there is any error (malloc), there will be no scroll

  if (s==2) {
    iscroll[snum].map2_width=ptr2[13]; iscroll[snum].map2_height=ptr2[14]; iscroll[snum].map2=(byte*)ptr2+64+ptr2[15]*4;
    if (iscroll[snum].w>iscroll[snum].map2_width) iscroll[snum].map_flags|=4;
    if (iscroll[snum].h>iscroll[snum].map2_height) iscroll[snum].map_flags|=8;
    if (ptr2[15]==0) { iscroll[snum].map2_x=0; iscroll[snum].map2_y=0; }
    else { iscroll[snum].map2_x=*((word*)ptr2+32); iscroll[snum].map2_y=*((word*)ptr2+33); }
    if ((iscroll[snum]._scr2=(byte*)malloc(iscroll[snum].w*(iscroll[snum].h+1)))==NULL) {
      free(iscroll[snum]._scr1);
      free(iscroll[snum].fast);
      iscroll[snum]._scr1 = NULL;
      iscroll[snum].fast = NULL;
      e(e100); return;
    }
    iscroll[snum].scr2=iscroll[snum]._scr2; iscroll[snum].block2=iscroll[snum].h;
    iscroll[snum].on=2; set_scroll(1,iscroll[snum].map2_x,iscroll[snum].map2_y);
  }

  iscroll[snum].on=s; // At the end, if there were no errors, set the scroll variable

  (scroll+snum)->x0=iscroll[snum].map1_x;
  (scroll+snum)->y0=iscroll[snum].map1_y;
  (scroll+snum)->x1=iscroll[snum].map2_x;
  (scroll+snum)->y1=iscroll[snum].map2_y;
}

//════════════════════════════════════════════════════════════════════════════
//      Refresh_scroll(snum)
//════════════════════════════════════════════════════════════════════════════

void refresh_scroll(void) {
  snum=opstack[sp];
  set_scroll(0,iscroll[snum].map1_x,iscroll[snum].map1_y);
  set_scroll(1,iscroll[snum].map2_x,iscroll[snum].map2_y);
}

//════════════════════════════════════════════════════════════════════════════
//      Move_scroll(snum) - moves the scroll automatically or manually
//════════════════════════════════════════════════════════════════════════════

void advance_scroll(int);

void _move_scroll(void) {
  snum=opstack[sp];
  if(snum<0||snum>9) { e(e107); return; }
  if (iscroll[snum].on==1) advance_scroll(0);
  else if (iscroll[snum].on==2) advance_scroll(1);
}

//════════════════════════════════════════════════════════════════════════════
//      Stop_scroll(snum)
//════════════════════════════════════════════════════════════════════════════

void stop_scroll(void) {

  snum=opstack[sp];

  if(snum<0||snum>9) { e(e107); return; }

  free(iscroll[snum]._scr1);
  free(iscroll[snum]._scr2);
  free(iscroll[snum].fast);
  iscroll[snum]._scr1 = iscroll[snum]._scr2 = NULL;
  iscroll[snum].fast = NULL;

  iscroll[snum].on=0;

  kill_invisible();

  (scroll+snum)->x0=0;
  (scroll+snum)->y0=0;
  (scroll+snum)->x1=0;
  (scroll+snum)->y1=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Function that kills scroll or mode-7 processes that are no longer visible
//════════════════════════════════════════════════════════════════════════════

void delete_process(int);

void kill_invisible(void) {
  int i,n;
  for (i=id_start; i<=id_end; i+=iloc_len) if (mem[i+_Status]) { n=0;
    if (mem[i+_Ctype]==1) for(n=0;n<10;n++)
      if (iscroll[n].on && (!mem[i+_Cnumber] || (mem[i+_Cnumber]&(1<<n)))) break;
    if (mem[i+_Ctype]==2) for(n=0;n<10;n++)
      if (im7[n].on && (!mem[i+_Cnumber] || (mem[i+_Cnumber]&(1<<n)))) break;
    if (n==10) delete_process(i);
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Get_id(type)
//════════════════════════════════════════════════════════════════════════════

void get_id(void) {
  int i,block;

  block=opstack[sp];
  if (mem[id+_IdScan]==0 || block!=-mem[id+_BlScan]) {
    mem[id+_BlScan]=-block; i=id_init;
  } else if (mem[id+_IdScan]>id_end) { opstack[sp]=0; return; }
         else i=mem[id+_IdScan];
  do {
    if (i!=id && mem[i+_Block]==block && (mem[i+_Status]==2 || mem[i+_Status]==4))
      { mem[id+_IdScan]=i+iloc_len; opstack[sp]=i; return; }
    i+=iloc_len;
  } while (i<=id_end);
  mem[id+_IdScan]=i; opstack[sp]=0; return;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_disx(angle,dist)
//════════════════════════════════════════════════════════════════════════════

void get_disx(void) {
  angle=(float)opstack[sp-1]/radian;
  opstack[sp-1]=(int)((float)cos(angle)*opstack[sp]); sp--;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_disy(angle,dist)
//════════════════════════════════════════════════════════════════════════════

void get_disy(void) {
  angle=(float)opstack[sp-1]/radian;
  opstack[sp-1]=-(int)((float)sin(angle)*opstack[sp]); sp--;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_angle(id);
//════════════════════════════════════════════════════════════════════════════

void get_angle(void) {
  bp=opstack[sp]; x=mem[bp+_X]-mem[id+_X]; y=mem[id+_Y]-mem[bp+_Y];
  if (!x && !y) opstack[sp]=0; else opstack[sp]=(float)atan2(y,x)*radian;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_dist(id);
//════════════════════════════════════════════════════════════════════════════

void get_dist(void) {
  int n=1;
  bp=opstack[sp]; x=mem[bp+_X]-mem[id+_X]; y=mem[id+_Y]-mem[bp+_Y];
  while (abs(x)+abs(y)>=46000) {
    n*=2; x/=2; y/=2;
  } opstack[sp]=sqrt(x*x+y*y)*n;
}

//════════════════════════════════════════════════════════════════════════════
//      Fade(%r,%g,%b,speed)
//════════════════════════════════════════════════════════════════════════════

void fade(void) {
  int r,g,b;
  r=opstack[sp-3]; g=opstack[sp-2]; b=opstack[sp-1];
  if (r<0) r=0; else if (r>200) r=200;
  if (g<0) g=0; else if (g>200) g=200;
  if (b<0) b=0; else if (b>200) b=200;
  dacout_r=64-r*64/100;
  dacout_g=64-g*64/100;
  dacout_b=64-b*64/100;
  dacout_speed=opstack[sp];

  if (now_dacout_r!=dacout_r || now_dacout_g!=dacout_g || now_dacout_b!=dacout_b)
    fading=1;

  sp-=3; opstack[sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Unload_fnt(font_code)
//════════════════════════════════════════════════════════════════════════════

void unload_fnt(void) {
  if (opstack[sp]<1 || opstack[sp]>=max_fonts) return;
  if (fonts[opstack[sp]]!=NULL) {
    free(fonts[opstack[sp]]);
    fonts[opstack[sp]]=NULL;
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Load_fnt(file) - Returns font_code
//════════════════════════════════════════════════════════════════════════════

void load_fnt(void) {
  byte * ptr;
  int old_clock=get_clock();
  int n,w,h,nglyphs,ifonts;
//printf("load font %s\n",(byte*)&mem[itxt+opstack[sp]]);
  for (ifonts=1;ifonts<max_fonts;ifonts++) if (!fonts[ifonts]) break;
  if (ifonts==max_fonts) { opstack[sp]=0; e(e113); return; }
  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) {
    opstack[sp]=0; e(e114);
  } else {
    fseek(io_file,0,SEEK_END); file_len=ftell(io_file);
    if ((ptr=(byte*)malloc(file_len))!=NULL) {
      fonts[ifonts]=ptr; fseek(io_file,0,SEEK_SET);
      fread(ptr,1,file_len,io_file); fclose(io_file);
      if (strcmp((char *)ptr,"fnt\x1a\x0d\x0a")) {
        fonts[ifonts]=0; e(e115); free(ptr); return;
      }
      if (process_fnt!=NULL) process_fnt((char *)ptr,file_len);
      w=0; h=0; nglyphs=0; fnt=(FNTTABLE*)((byte*)ptr+1356);
      for (n=0;n<256;n++) {
        if (fnt[n].width) { w+=fnt[n].width; nglyphs++; }
        if (fnt[n].height+fnt[n].incY>h) h=fnt[n].height+fnt[n].incY;
      }
      f_i[ifonts].width=w/nglyphs;
      f_i[ifonts].space=(w/nglyphs)/2;
      f_i[ifonts].spacing=0;
      f_i[ifonts].height=h;
      opstack[sp]=ifonts;
    } else { fclose(io_file); opstack[sp]=0; e(e118); }
  } clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Write(font,x,y,center,ptr)
//════════════════════════════════════════════════════════════════════════════

void __write(void) {
  int f=opstack[sp-4];
  if (f<0 || f>=max_fonts) { e(e116); f=0; }
  if (fonts[f]==0) { e(e116); f=0; }
  x=1; while (texts[x].font && x<max_texts) x++;
  if (x<max_texts) {
    texts[x].type=0;
    texts[x].ptr=itxt+opstack[sp--];
    if (opstack[sp]<0 || opstack[sp]>8) e(e117);
    texts[x].center=opstack[sp--];
    texts[x].y=opstack[sp--];
    texts[x].x=opstack[sp--];
    texts[x].font=(byte*)fonts[f];
    opstack[sp]=x;
  } else { sp-=4; opstack[sp]=0; e(e118); }
}

//════════════════════════════════════════════════════════════════════════════
//      Write_int(font,x,y,center,&num)
//════════════════════════════════════════════════════════════════════════════

void write_int(void) {
  int f=opstack[sp-4];
  if (f<0 || f>=max_fonts) { e(e116); f=0; }
  if (fonts[f]==0) { e(e116); f=0; }
  x=1; while (texts[x].font && x<max_texts) x++;
  if (x<max_texts) {
    texts[x].type=1;
    texts[x].ptr=opstack[sp--];
    if (opstack[sp]<0 || opstack[sp]>8) e(e117);
    texts[x].center=opstack[sp--];
    texts[x].y=opstack[sp--];
    texts[x].x=opstack[sp--];
    texts[x].font=(byte*)fonts[f];
    opstack[sp]=x;
  } else { sp-=4; opstack[sp]=0; e(e118); }
}

//════════════════════════════════════════════════════════════════════════════
//      Delete_text(t_id or all_text)
//════════════════════════════════════════════════════════════════════════════

void delete_text(void) {
  x=opstack[sp]; if (x<max_texts && x>0) texts[x].font=0;
  else if (x==0) {
    x=1; do texts[x++].font=0; while (x<max_texts);
  } else e(e119);
}

//════════════════════════════════════════════════════════════════════════════
//      Move_text(t_id,x,y)
//════════════════════════════════════════════════════════════════════════════

void move_text(void) {
  x=opstack[sp-2]; if (x<max_texts && x>0) {
    texts[x].x=opstack[sp-1]; texts[x].y=opstack[sp];
  } else e(e119); sp-=2;
}

//════════════════════════════════════════════════════════════════════════════
//      Unload_fpg(code) - Returns the file code 0..max_fpgs
//════════════════════════════════════════════════════════════════════════════

void unload_fpg(void) {
  int c;
  c=opstack[sp]; opstack[sp]=0;
  if (c<max_fpgs && c>=0) {
    if (g[c].fpg!=0) { free(g[c].fpg); g[c].fpg=0; } else e(e109);
    if (g[c].grf!=0) {
      if (c) { free(g[c].grf); g[c].grf=0; }
      else { memset(g[c].grf,0,sizeof(int*)*1000); }
    }
  } else e(e109);
}

//════════════════════════════════════════════════════════════════════════════
//      Rand(min,max)
//════════════════════════════════════════════════════════════════════════════

union {byte b[128]; int d[32];} seed; // Random seed (127 bytes + PTR)

byte rnd(void) {
byte ptr;
  ptr=seed.b[127];
  if ((seed.b[127]=(ptr+seed.b[ptr])&127)==127) seed.b[127]=0;
  return(seed.b[seed.b[127]]+=++ptr);
}

void divrandom(void) {
  int min,max;
  max=opstack[sp--]; min=opstack[sp];
  opstack[sp]=_random(min,max);
}

int _random(int min,int max) {
  int r;
  if (max<min) swap(max,min);
  r=(((rnd()&127)*256+rnd())*256+rnd())*256+rnd();
  return((r%(max-min+1))+min);
}

//════════════════════════════════════════════════════════════════════════════
//      Rand_seed(n)
//════════════════════════════════════════════════════════════════════════════

void init_rnd(int n){
  int a;
  for (a=0;a<32;a++)seed.d[a]=n;
  for (a=0;a<2048;a++) rnd();
}

void rand_seed(void) { init_rnd(opstack[sp]); }

//════════════════════════════════════════════════════════════════════════════
//      Define_region(n,x,y,w,h)
//════════════════════════════════════════════════════════════════════════════

void define_region(void) {
  int n,x,y,w,h;

  h=opstack[sp--]; w=opstack[sp--];
  y=opstack[sp--]; x=opstack[sp--];

  n=opstack[sp];

  if (x<0) { w+=x; x=0; }
  if (y<0) { h+=y; y=0; }
  if (x+w>vga_width) w=vga_width-x;
  if (y+h>vga_height) h=vga_height-y;
  if (w<0 || h<0) { e(e120); return; }

  if (n>=0 && n<max_region) {
    region[n].x0=x; region[n].y0=y;
    region[n].x1=x+w; region[n].y1=y+h;
    opstack[sp]=1;
  } else { opstack[sp]=0; e(e108); }
}

//════════════════════════════════════════════════════════════════════════════
//      Xput(file,graph,x,y,angle,size,flags,region)
//════════════════════════════════════════════════════════════════════════════

void _xput(void) {
  int file,graph,x,y,angle,size,flags,reg;

  reg=opstack[sp--]; flags=opstack[sp--];
  size=opstack[sp--]; angle=opstack[sp--];
  y=opstack[sp--]; x=opstack[sp--];
  graph=opstack[sp--]; file=opstack[sp];

  put_sprite(file,graph,x,y,angle,size,flags,reg,copy_buffer2,vga_width,vga_height);

}

//════════════════════════════════════════════════════════════════════════════
//      Put(file,graph,x,y)
//════════════════════════════════════════════════════════════════════════════

void _put(void) {
  int file,graph,x,y;

  y=opstack[sp--]; x=opstack[sp--];
  graph=opstack[sp--]; file=opstack[sp];

  put_sprite(file,graph,x,y,0,100,0,0,copy_buffer2,vga_width,vga_height);

}

//════════════════════════════════════════════════════════════════════════════
//      Map_xput(file,graph1,graph2,x,y,angle,size,flags)
//════════════════════════════════════════════════════════════════════════════

void map_xput(void) {
  int file,graph1,graph2,x,y,angle,size,flags;
  int * ptr;

  flags=opstack[sp--]; size=opstack[sp--]; angle=opstack[sp--];
  y=opstack[sp--]; x=opstack[sp--];
  graph2=opstack[sp--]; graph1=opstack[sp--]; file=opstack[sp];

  if (file>max_fpgs || file<0) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph1<=0 || graph1>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }

  if ((ptr=g[file].grf[graph1])!=NULL) {
    put_sprite(file,graph2,x,y,angle,size,flags,-1,(byte*)ptr+64+ptr[15]*4,ptr[13],ptr[14]);
  } else e(e121);

}

//════════════════════════════════════════════════════════════════════════════
//      Map_put(file,graph1,graph2,x,y)
//════════════════════════════════════════════════════════════════════════════

void map_put(void) {
  int file,graph1,graph2,x,y;
  int * ptr;

  y=opstack[sp--]; x=opstack[sp--];
  graph2=opstack[sp--]; graph1=opstack[sp--]; file=opstack[sp];

  if (file>max_fpgs || file<0) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph1<=0 || graph1>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }

  if ((ptr=g[file].grf[graph1])!=NULL) {
    put_sprite(file,graph2,x,y,0,100,0,-1,(byte*)ptr+64+ptr[15]*4,ptr[13],ptr[14]);
  } else e(e121);

}

//════════════════════════════════════════════════════════════════════════════
//      Map_block_copy(file,dest_graph,x_dest,y_dest,graph,x,y,w,h)
//════════════════════════════════════════════════════════════════════════════

void map_block_copy(void) {
  int file,graphd,xd,yd;
  int graph,x,y,w,h;
  int * ptrd,* ptr;
  byte * _copy=copy_buffer, * si;
  int _vga_width=vga_width,_vga_height=vga_height;

  h=opstack[sp--]; w=opstack[sp--];
  y=opstack[sp--]; x=opstack[sp--]; graph=opstack[sp--];
  yd=opstack[sp--]; xd=opstack[sp--]; graphd=opstack[sp--];
  file=opstack[sp];
//printf("map block_copy file: %d\n,");
  if (file>max_fpgs || file<0) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graphd<=0 || graphd>=max_grf) { e(e110); return; }
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }

  if ((ptrd=g[file].grf[graphd])!=NULL) {
    if ((ptr=g[file].grf[graph])!=NULL) {

      vga_width=ptrd[13]; vga_height=ptrd[14];
      copy_buffer=(byte*)ptrd+64+ptrd[15]*4;

      if (xd>0) clipx0=xd; else clipx0=0;
      if (yd>0) clipy0=yd; else clipy0=0;
      if (xd+w<vga_width) clipx1=xd+w; else clipx1=vga_width;
      if (yd+h<vga_height) clipy1=yd+h; else clipy1=vga_height;

      if (clipx0>=vga_width || clipx1<=0) goto no;
      if (clipy0>=vga_height || clipy1<=0) goto no;
      if (clipx0>=clipx1 || clipy0>=clipy1) goto no;

      w=ptr[13]; h=ptr[14];
      si=(byte*)ptr+64+ptr[15]*4;
      x=xd-x; y=yd-y;

      if (x>=clipx0 && x+w<=clipx1 && y>=clipy0 && y+h<=clipy1) // Draw sprite without clipping
        sp_normal(si,x,y,w,h,0);
      else if (x<clipx1 && y<clipy1 && x+w>clipx0 && y+h>clipy0) // Draw clipped sprite
        sp_clipped(si,x,y,w,h,0);

      no: copy_buffer=_copy; vga_width=_vga_width; vga_height=_vga_height;
    } else e(e121);
  } else e(e121);

}

//════════════════════════════════════════════════════════════════════════════
//      Put_screen(file,graph)
//════════════════════════════════════════════════════════════════════════════

void put_screen(void) {
  int file,graph;
  short xg,yg;
  int * ptr;

  graph=opstack[sp--]; file=opstack[sp];

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  if ((ptr=g[file].grf[graph])==NULL) { e(e121); return; }

  if (ptr[15]==0 || *((word*)ptr+32)==65535) { xg=ptr[13]/2; yg=ptr[14]/2;
  } else { xg=*((word*)ptr+32); yg=*((word*)ptr+33); }

  memset(copy_buffer2,0,vga_width*vga_height);
  put_sprite(file,graph,xg,yg,0,100,0,0,copy_buffer2,vga_width,vga_height);

}

//════════════════════════════════════════════════════════════════════════════
//      Put_pixel(x,y,color)
//════════════════════════════════════════════════════════════════════════════

void put_pixel(void) {
  int x,y,color;

  color=opstack[sp--]; y=opstack[sp--]; x=opstack[sp];
  if (x>=0 && y>=0 && x<vga_width && y<vga_height) {
    *(copy_buffer2+x+y*vga_width)=color;
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Get_pixel(x,y)
//════════════════════════════════════════════════════════════════════════════

void get_pixel(void) {
  int x,y;

  y=opstack[sp--]; x=opstack[sp];
  if (x>=0 && y>=0 && x<vga_width && y<vga_height) {
    opstack[sp]=(int)(*(copy_buffer2+x+y*vga_width));
  } else opstack[sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Map_put_pixel(file,graph,x,y,color)
//════════════════════════════════════════════════════════════════════════════

void map_put_pixel(void) {
  int file,graph,x,y,color;
  int * ptr;
  byte * si;

  color=opstack[sp--]; y=opstack[sp--]; x=opstack[sp--];
  graph=opstack[sp--]; file=opstack[sp]; 

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  if ((ptr=g[file].grf[graph])==NULL) { e(e121); return; }

  if (x>=0 && y>=0 && x<ptr[13] && y<ptr[14]) {
    si=(byte*)ptr+64+ptr[15]*4;
    *(si+x+y*ptr[13])=color;
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Map_get_pixel(file,graph,x,y)
//════════════════════════════════════════════════════════════════════════════

void map_get_pixel(void) {
  int file,graph,x,y;
  int * ptr;
  byte * si;

  y=opstack[sp--]; x=opstack[sp--];
  graph=opstack[sp--]; file=opstack[sp];

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  if ((ptr=g[file].grf[graph])==NULL) { e(e121); return; }

  if (x>=0 && y>=0 && x<ptr[13] && y<ptr[14]) {
    si=(byte*)ptr+64+ptr[15]*4;
    opstack[sp]=(int)(*(si+x+y*ptr[13]));
  } else opstack[sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_point(file,graph,n,&x,&y)
//════════════════════════════════════════════════════════════════════════════

void get_point(void) {
  int file,graph,n,dx,dy;
  int * ptr;
  short * p;

  dy=opstack[sp--]; dx=opstack[sp--]; n=opstack[sp--];
  graph=opstack[sp--]; file=opstack[sp]; opstack[sp]=0;

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  if ((ptr=g[file].grf[graph])==NULL) { e(e121); return; }

  if (n>=0 || n<ptr[15]) { p=(short*)&ptr[16]; mem[dx]=p[n*2]; mem[dy]=p[n*2+1]; }

}

//════════════════════════════════════════════════════════════════════════════
//      Clear_screen()
//════════════════════════════════════════════════════════════════════════════

void clear_screen(void) {
  memset(copy_buffer2,0,vga_width*vga_height);
  sp++;
}

//════════════════════════════════════════════════════════════════════════════
//      Save(file,offset,length)
//════════════════════════════════════════════════════════════════════════════

#ifdef DEBUG // Version with debugger.

FILE * open_save_file(char * file) {
  FILE * f;
  char drive[_MAX_DRIVE+1];
  char dir[_MAX_DIR+1];
  char fname[_MAX_FNAME+1];
  char ext[_MAX_EXT+1];

  strcpy(full,file);
  if ((f=fopen(full,"wb"))==NULL) {                     // "dir\file.ext"
    if (_fullpath(full,file,_MAX_PATH)==NULL) return(NULL);
    _splitpath(full,drive,dir,fname,ext);
    if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
    if (strlen(full) && file[0]!='/') strcat(full,"/");
    strcat(full,file);
    if ((f=fopen(full,"wb"))==NULL) {                   // "ext\dir\file.ext"
      strcpy(full,fname);
      strcat(full,ext);
      if ((f=fopen(full,"rb"))!=NULL) { // If it is already in the div root ...
        fclose(f);
        if ((f=fopen(full,"wb"))==NULL) {                 // "file.ext"
          strcpy(full,"");
          return(NULL);
        } else return(f);
      } else {
        if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
        if (strlen(full)) strcat(full,"/");
        strcat(full,fname);
        strcat(full,ext);
        if ((f=fopen(full,"wb"))==NULL) {               // "ext\file.ext"
          if (strchr(ext,'.')==NULL) mkdir(ext); else mkdir(strchr(ext,'.')+1);
          if ((f=fopen(full,"wb"))==NULL) {               // "ext\file.ext"
            strcpy(full,fname);
            strcat(full,ext);
            if ((f=fopen(full,"wb"))==NULL) {                 // "file.ext"
              strcpy(full,"");
              return(NULL);
            } else return(f);
          } else return(f);
        } else return(f);
      }
    } else return(f);
  } else return(f);
}

void save(void) {
  int offset,len;
  int old_clock=get_clock();

  len=opstack[sp--]; offset=opstack[sp--];
  if (offset<header_len || offset+len>imem_max) { opstack[sp]=0; e(e122); return; }
  io_file=open_save_file((byte*)&mem[itxt+opstack[sp]]);
  if (io_file==NULL) { opstack[sp]=0; e(e123); return; }
  if (fwrite(&mem[offset],4,len,io_file)!=len) e(e124);

  fclose(io_file); clock_ticks=old_clock;
}

#else         // Installations version.

FILE * open_save_file(char * file) {
  FILE * f;
  char drive[_MAX_DRIVE+1];
  char dir[_MAX_DIR+1];
  char fname[_MAX_FNAME+1];
  char ext[_MAX_EXT+1];
  // fix the path
  char *ff = (char *)file;
  
//  printf("incoming file: %s\n",file);
  
  while (*ff!=0) {
	if(*ff =='\\') *ff='/';
	ff++;
  }
  
//  printf("Looking for save file: %s\n",file);
  strcpy(full,file);
  if (_fullpath(full,file,_MAX_PATH)==NULL) return(NULL);
  _splitpath(full,drive,dir,fname,ext);

  if (strchr(ext,'.')==NULL) strcpy(full,ext); else strcpy(full,strchr(ext,'.')+1);
  if (strlen(full)) strcat(full,"/");
  strcat(full,fname);
  strcat(full,ext);
  printf("Looking for save file: %s\n",full);

  if ((f=fopen(full,"wb"))==NULL) {               // "ext\file.ext"
    strcpy(full,fname);
    strcat(full,ext);
  printf("Looking for save file: %s\n",full);

    if ((f=fopen(full,"wb"))==NULL) {                 // "file.ext"
      strcpy(full,"");
      return(NULL);
    } else return(f);
  } else return(f);
}

void save(void) {
  int offset,len;
  int old_clock=get_clock();

  len=opstack[sp--]; offset=opstack[sp--];
  if (offset<header_len || offset+len>imem_max) { opstack[sp]=0; e(e122); return; }
  io_file=open_save_file((char*)&mem[itxt+opstack[sp]]);
  if (io_file==NULL) {
    opstack[sp]=0;
//    e(e123); // NOTE! So that it does not give an error on CD-ROMs
    return;
  }
//  if (fwrite(&mem[offset],4,len,io_file)!=len) e(e124);
  fwrite(&mem[offset],4,len,io_file);
  fclose(io_file);
  clock_ticks=old_clock;
}

#endif

//════════════════════════════════════════════════════════════════════════════
//      Load(file,offset)
//════════════════════════════════════════════════════════════════════════════

void load(void) {
  int offset,len;
  int old_clock=get_clock();

  offset=opstack[sp--];
  if (offset<header_len) { opstack[sp]=0; e(e125); return; }
  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) { opstack[sp]=0; e(e126); return; }
  fseek(io_file,0,SEEK_END); len=ftell(io_file)/4; fseek(io_file,0,SEEK_SET);
  if (offset+len>imem_max) { opstack[sp]=0; e(e125); return; }
  if (fread(&mem[offset],4,len,io_file)!=len) e(e127); fclose(io_file);
  clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Set_mode(mode)
//════════════════════════════════════════════════════════════════════════════

void set_mode(void) {
  int n;

  #ifdef DEBUG
  if (v.type) new_mode=1; // Notify the debugger of a video mode change
  #endif

  vga_width=opstack[sp]/1000; vga_height=opstack[sp]%1000;

  dacout_r=64; dacout_g=64; dacout_b=64; dacout_speed=8;
  while (now_dacout_r!=dacout_r || now_dacout_g!=dacout_g || now_dacout_b!=dacout_b) {
    set_palette(); set_dac(); //LoopSound();
  }

  free(copy_buffer); free(copy_buffer2);
  copy_buffer = copy_buffer2 = NULL;

  #ifdef DEBUG
  free(copy_buffer_debug);
  #endif

  if((copy_buffer=(byte *) malloc(vga_width*vga_height))==NULL) exer(1);
  memset(copy_buffer,0,vga_width*vga_height);

  if((copy_buffer2=(byte *) malloc(vga_width*vga_height))==NULL) exer(1);
  memset(copy_buffer2,0,vga_width*vga_height);

  #ifdef DEBUG
  if((copy_buffer_debug=(char *) malloc(vga_width*vga_height))==NULL) exer(1);
  memset(copy_buffer_debug,0,vga_width*vga_height);
  #endif

  if (set_video_mode!=NULL) set_video_mode(); else svmode();

  mouse_window();

  dacout_speed=0; set_dac();

  for (n=0;n<10;n++) {
    if (iscroll[n].on) { opstack[sp]=n; stop_scroll(); iscroll[n].on=0; }
    if (im7[n].on) { opstack[sp]=n; stop_mode7(); iscroll[n].on=0; }
  } opstack[sp]=0;

  region[0].x0=0; region[0].y0=0;
  region[0].x1=vga_width; region[0].y1=vga_height;

  #ifdef DEBUG
  init_big();
  #endif

  fade_on(); sp--;
}

//════════════════════════════════════════════════════════════════════════════
//      Load_pcm(file,loop)
//════════════════════════════════════════════════════════════════════════════

void load_pcm(void) {
  FILE * f;
  char *ptr;
  int loop;
  int old_clock=get_clock();

  loop=opstack[sp--];
  if ((f=div_open_file((byte*)&mem[itxt+opstack[sp]]))!=NULL) {
      fseek(f,0,SEEK_END); file_len=ftell(f);
      if ((ptr=(char *)malloc(file_len))!=NULL) {
        fseek(f,0,SEEK_SET);
        fread(ptr,1,file_len,f);
        fclose(f);
       
		opstack[sp]=LoadSound(ptr,file_len,loop);

		free(ptr);

      } else { fclose(f); opstack[sp]=0; e(e128); return; }
  } else e(e128);
  clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Unload_pcm(sound_id)
//════════════════════════════════════════════════════════════════════════════

void unload_pcm(void) {
  UnloadSound(opstack[sp]);
}

//════════════════════════════════════════════════════════════════════════════
//      Sound(sound_id,volume,frequency)
//════════════════════════════════════════════════════════════════════════════

void _sound(void) {
  int vol,freq;
  freq=opstack[sp--]; vol=opstack[sp--];
  if (freq) opstack[sp]=DivPlaySound(opstack[sp],vol,freq);
  // if (opstack[sp]==-1) e(e129);
}

//════════════════════════════════════════════════════════════════════════════
//      Stop_sound(channel_id)
//════════════════════════════════════════════════════════════════════════════

void stop_sound(void) {
  StopSound(opstack[sp]);
}

//════════════════════════════════════════════════════════════════════════════
//      Change_sound(channel_id,volume,frequency)
//════════════════════════════════════════════════════════════════════════════

void change_sound(void) {
  int vol,freq;
  freq=opstack[sp--]; vol=opstack[sp--];
  if (freq<16) freq=16; if (vol<0) vol=0;
  ChangeSound(opstack[sp],vol,freq);
}

//════════════════════════════════════════════════════════════════════════════
//      Set_fps(num fps,max num skips)
//════════════════════════════════════════════════════════════════════════════

void set_fps(void) {
  max_skips=opstack[sp--];
#ifdef __EMSCRIPTEN__
	max_skips=2;
#endif
  if (max_skips<0) max_skips=0;
  if (max_skips>10) max_skips=10;
  if (opstack[sp]<4) opstack[sp]=4;
  if (opstack[sp]>100) opstack[sp]=100;
  printf("setting fps(%d,%d)\n",opstack[sp],max_skips);
  dfps = opstack[sp];
  iclock=100.0/(double)opstack[sp];
}

//════════════════════════════════════════════════════════════════════════════
//      Start_fli("file",x,y) returns num frames
//════════════════════════════════════════════════════════════════════════════

void start_fli(void) {

	int x,y;
	y=opstack[sp--]; x=opstack[sp--];
#ifdef USE_FLI

  if ((io_file=div_open_file((byte*)&mem[itxt+opstack[sp]]))==NULL) {
    opstack[sp]=0; e(e147);
  } else {
    fclose(io_file);
    opstack[sp]=StartFLI(full,(char *)copy_buffer2,vga_width,vga_height,x,y);
    if (opstack[sp]==0) e(e130);
  }
//  opstack[sp]=StartFLI((byte*)&mem[itxt+opstack[sp]],copy_buffer2,vga_width,vga_height,x,y);
//  if (opstack[sp]==0) e(e130);
#endif
}

//════════════════════════════════════════════════════════════════════════════
//      Frame_fli() returns 0-end of fli, 1-continues
//════════════════════════════════════════════════════════════════════════════

void frame_fli(void) {
  opstack[++sp]=Nextframe();
}

//════════════════════════════════════════════════════════════════════════════
//      End_fli()
//════════════════════════════════════════════════════════════════════════════

void end_fli(void) {
  EndFli(); sp++;
}

//════════════════════════════════════════════════════════════════════════════
//      Reset_fli()
//════════════════════════════════════════════════════════════════════════════

void reset_fli(void) {
  ResetFli(); sp++;
}

//════════════════════════════════════════════════════════════════════════════
//      System("command")
//════════════════════════════════════════════════════════════════════════════

#ifndef DEBUG

void read_mouse(void) {
#ifdef DOS
  union REGS regs;

  memset(&regs,0,sizeof(regs));
  regs.w.ax=3;
  int386(0x033,&regs,&regs);
  mouse->x=regs.w.cx>>1;
  mouse->y=regs.w.dx;
#else
// read sdl mouse
#endif

}

#endif

void _system(void) {
	
  char cwork[256];

#ifdef STDOUTLOG
printf("system call not implemented yet\n");
#endif

return;


  if (system(NULL)) {
    if (!strcmp(strupr((char*)&mem[itxt+opstack[sp]]),"COMMAND.COM")) {
#ifdef DOS
      _setvideomode(_TEXTC80);
#endif
      getcwd(cwork,256);
      system("command.com");
      chdir(cwork);
      svmode(); set_dac();
      mouse_window();
      set_mouse(mouse->x,mouse->y);
      read_mouse();
      blit_full=1;
    } else system((char*)&mem[itxt+opstack[sp]]);
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Fget_dist(x0,y0,x1,y1);
//════════════════════════════════════════════════════════════════════════════

void fget_dist(void) {
  int x0,y0,x1,y1,n=1;
  y1=opstack[sp--]; x1=opstack[sp--];
  y0=opstack[sp--]; x0=opstack[sp];
  x0=abs(x1-x0); y0=abs(y1-y0);
  while (x0+y0>=46000) {
    n*=2; x0/=2; y0/=2;
  } opstack[sp]=sqrt(x0*x0+y0*y0)*n;
}

//════════════════════════════════════════════════════════════════════════════
//      Fget_angle(x0,y0,x1,y1);
//════════════════════════════════════════════════════════════════════════════


void fget_angle(void) {
  int x0,y0,x1,y1;
  y1=opstack[sp--]; x1=opstack[sp--];
  y0=opstack[sp--]; x0=opstack[sp];
  x0=x1-x0; y0=y0-y1;
  if (!x0 && !y0) opstack[sp]=0;
  else opstack[sp]=(float)atan2(y0,x0)*radian;
}

//════════════════════════════════════════════════════════════════════════════
//      Play_cd(track,mode);
//════════════════════════════════════════════════════════════════════════════

void _play_cd(void) {
#ifdef DOS
  int p,m;
  m=opstack[sp--]; p=opstack[sp];
  Stop_CD();
  if (p<1) return;
  Play_CD(p,m);
#endif
}

//════════════════════════════════════════════════════════════════════════════
//      Stop_cd();
//════════════════════════════════════════════════════════════════════════════

void _stop_cd(void) {
#ifdef DOS
  Stop_CD(); 
#endif  
sp++;
}

//════════════════════════════════════════════════════════════════════════════
//      Is_playing_cd();
//════════════════════════════════════════════════════════════════════════════

unsigned int get_cd_error(void);

void _is_playing_cd(void) {
#ifdef DOS
  if (get_cd_error()&0x200) 
	opstack[++sp]=1; 
  else 
#endif
    opstack[++sp]=0;

}

//════════════════════════════════════════════════════════════════════════════
//      Start_mode7(n,file,graph1,graph2,region,horizon)
//════════════════════════════════════════════════════════════════════════════

void start_mode7(void) {
  int n,m,file,graph1,graph2,reg;
  int *ptr1,*ptr2;

  m=opstack[sp--]; reg=opstack[sp--];
  graph2=opstack[sp--]; graph1=opstack[sp--];
  file=opstack[sp--]; n=opstack[sp]; opstack[sp]=0;

  if (n<0||n>9) { e(e131); return; }
  (m7+n)->horizon=m;
  im7[n].map=NULL; im7[n].ext=NULL;

  if (im7[n].on) { opstack[sp]=n; stop_mode7(); }

  if (reg>=0 && reg<max_region) {
    im7[n].x=region[reg].x0; im7[n].y=region[reg].y0;
    im7[n].w=region[reg].x1-region[reg].x0;
    im7[n].h=region[reg].y1-region[reg].y0;
  } else { e(e108); return; }

  if (im7[n].w==0 || im7[n].h==0) { e(e146); return; }

  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph1<0 || graph1>=max_grf) { e(e110); return; }
  if (graph2<0 || graph2>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  ptr1=g[file].grf[graph1]; ptr2=g[file].grf[graph2];
  if (ptr1==NULL && ptr2==NULL) { e(e132); return; }
  if (ptr1==NULL) { ptr1=ptr2; ptr2=NULL; }

  im7[n].map_width=ptr1[13]; im7[n].map_height=ptr1[14];
  im7[n].map=(byte*)ptr1+64+ptr1[15]*4;

  if (ptr2!=NULL) { im7[n].ext_width=ptr2[13]; im7[n].ext_height=ptr2[14]; } else im7[n].ext_width=0;

  switch(im7[n].ext_width) {
    case 1: case 2: case 4: case 8: case 16: case 32: case 64: case 128:
    case 256: case 512: case 1024: case 2048: case 4096: case 8192: break;
    default: im7[n].ext_width=0; }

  switch(im7[n].ext_height) {
    case 1: case 2: case 4: case 8: case 16: case 32: case 64: case 128:
    case 256: case 512: case 1024: case 2048: case 4096: case 8192: break;
    default: im7[n].ext_height=0; }

  if (im7[n].ext_width && im7[n].ext_height) im7[n].ext=(byte*)ptr2+64+ptr2[15]*4; else im7[n].ext=NULL;

  im7[n].on=1; // At the end, if there were no errors, set the m7 variable
}

//════════════════════════════════════════════════════════════════════════════
//      Stop_mode7(n)
//════════════════════════════════════════════════════════════════════════════

void stop_mode7(void) {
  int n=opstack[sp];

  if (n<0||n>9){ e(e131); return; }
  im7[n].on=0;
  im7[n].map=NULL; im7[n].ext=NULL;
  kill_invisible();
}

//════════════════════════════════════════════════════════════════════════════
//      Advance(dist)
//════════════════════════════════════════════════════════════════════════════

void advance(void) {
  mem[id+_X]+=get_distx(mem[id+_Angle],opstack[sp]);
  mem[id+_Y]+=get_disty(mem[id+_Angle],opstack[sp]);
}

//════════════════════════════════════════════════════════════════════════════
//      Abs(value)
//════════════════════════════════════════════════════════════════════════════

void _abs(void) {
  opstack[sp]=abs(opstack[sp]);
}

//════════════════════════════════════════════════════════════════════════════
//      Fade_On()
//════════════════════════════════════════════════════════════════════════════

void fade_on(void) {
  dacout_r=0; dacout_g=0; dacout_b=0; dacout_speed=8; sp++;
  if (now_dacout_r!=dacout_r || now_dacout_g!=dacout_g || now_dacout_b!=dacout_b) fading=1;
}

//════════════════════════════════════════════════════════════════════════════
//      Fade_Off()
//════════════════════════════════════════════════════════════════════════════

void fade_off(void) {
  int old_clock=get_clock();
  dacout_r=64; dacout_g=64; dacout_b=64; dacout_speed=8;
  while (now_dacout_r!=dacout_r || now_dacout_g!=dacout_g || now_dacout_b!=dacout_b) {
    set_palette(); set_dac(); //LoopSound();
  } fading=0; sp++; clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Sqrt(n)
//════════════════════════════════════════════════════════════════════════════

void _sqrt(void) {
  int x=abs(opstack[sp]);
  if (x<2147483648) opstack[sp]=sqrt(x); else opstack[sp]=999999999;
}

//════════════════════════════════════════════════════════════════════════════
//      Pow(n,m)
//════════════════════════════════════════════════════════════════════════════

void _pow(void) {
  int n,m;
  m=opstack[sp--]; n=opstack[sp];
  if (m>1) {
    m--; do { opstack[sp]*=n; } while (--m);
  } else if (m==0) {
    opstack[sp]=1;
  } else if (m<0) {
    opstack[sp]=0;
  }
}

//════════════════════════════════════════════════════════════════════════════
//      Near_angle(angle1,angle2,angle_inc) - returns "new_angle1"
//════════════════════════════════════════════════════════════════════════════

void near_angle(void) {
  int a1,a2,i;
  i=abs(opstack[sp--]); a2=opstack[sp--]; a1=opstack[sp];
  while (a1<a2-pi) a1+=2*pi;
  while (a1>a2+pi) a1-=2*pi;
  if (a1<a2) {
    a1+=i; if (a1>a2) a1=a2;
  } else {
    a1-=i; if (a1<a2) a1=a2;
  } opstack[sp]=a1;
}

//════════════════════════════════════════════════════════════════════════════
//      Let_me_alone()
//════════════════════════════════════════════════════════════════════════════

void let_me_alone(void) {
  int i;
  for (i=id_start; i<=id_end; i+=iloc_len)
    if (i!=id && mem[i+_Status]) mem[i+_Status]=1;
  opstack[++sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Exit("Message",error_level)
//════════════════════════════════════════════════════════════════════════════

void _exit_dos(void) {
#ifdef LIBRETRO
  div1_lr_exit(opstack[sp]);
#else
  #ifdef DEBUG
  FILE * f;
  #endif

#ifdef DIVDLL
  while (nDLL--) DIV_UnLoadDll(pe[nDLL]);
#endif

#ifdef NETLIB
  if (network_initialization) net_end();
#endif

  rvmode();
  EndSound();
  mouse_off();
  kbdReset();

  #ifdef DEBUG
  if ((f=fopen("system/exec.err","wb"))!=NULL) {
    fwrite("\x0\x0\x0\x0",4,1,f);
    fwrite(&opstack[sp],4,1,f);
    fwrite(&mem[itxt+opstack[sp-1]],1,strlen((char*)(&mem[itxt+opstack[sp-1]]))+1,f);
    fclose(f);
  }
  #else
  //printf("%s",&mem[itxt+opstack[sp-1]]);
  #endif

  exit(opstack[sp]);
#endif
}

//════════════════════════════════════════════════════════════════════════════
//      Roll_palette(initial_color,num_colors,inc)
//════════════════════════════════════════════════════════════════════════════

void roll_palette(void) {
  int c,n,i,x,color;
  char pal[768];

  i=opstack[sp--]; n=abs(opstack[sp--]); c=abs(opstack[sp])%256;
  if (n+c>256) n=256-c;
  for (x=c;x<c+n;x++) {
    color=x+i-c;
    while (color<0) color+=n;
    while (color>=n) color-=n;
    color+=c;
    memcpy(&pal[color*3],&palette[x*3],3);
  } memcpy(&palette[c*3],&pal[c*3],n*3);
}

//════════════════════════════════════════════════════════════════════════════
//      Get_real_point(n,&x,&y)
//════════════════════════════════════════════════════════════════════════════

void get_real_point(void) {
  int x,y,w,h,xg,yg;
  int n,dx,dy,px,py;
  int * ptr;
  float ang,dist;
  short * p;

  dy=opstack[sp--]; dx=opstack[sp--]; n=opstack[sp];

  if (mem[id+_File]>max_fpgs || mem[id+_File]<0) { e(e109); return; }
  if (mem[id+_File]) max_grf=1000; else max_grf=2000;
  if (mem[id+_Graph]<=0 || mem[id+_Graph]>=max_grf) { e(e110); return; }
  if (g[mem[id+_File]].grf==NULL) { e(e111); return; }
  if ((ptr=g[mem[id+_File]].grf[mem[id+_Graph]])==NULL) { e(e121); return; }

  if (n>=0 || n<ptr[15]) {
    p=(short*)&ptr[16]; px=p[n*2]; py=p[n*2+1];

    x=mem[id+_X]; y=mem[id+_Y];
    if (mem[id+_Resolution]>0) { x/=mem[id+_Resolution]; y/=mem[id+_Resolution]; }

    w=ptr[13]; h=ptr[14];

    if (ptr[15]==0 || *((word*)ptr+32)==65535) { xg=ptr[13]/2; yg=ptr[14]/2;
    } else { xg=*((word*)ptr+32); yg=*((word*)ptr+33); }

    if (mem[id+_Angle]!=0) {
      px-=xg; py-=yg;
      if (!px && !py) { px=x; py=y; } else {
        if (!px) { if (py>0) ang=-1.5708; else ang=1.5708;
        } else ang=atan2(-py,px);
        ang+=((float)mem[id+_Angle])/radian;
        dist=sqrt(px*px+py*py)*mem[id+_Size]/100;
        if (mem[id+_Flags]&1) px=x-cos(ang)*dist; else px=x+cos(ang)*dist;
        if (mem[id+_Flags]&2) py=y+sin(ang)*dist; else py=y-sin(ang)*dist;
      }
    } else if (mem[id+_Size]!=100) {
      if (mem[id+_Flags]&1) px=x+(xg-px)*mem[id+_Size]/100; else px=x+(px-xg)*mem[id+_Size]/100;
      if (mem[id+_Flags]&2) py=y+(yg-py)*mem[id+_Size]/100; else py=y+(py-yg)*mem[id+_Size]/100;
    } else {
      if (mem[id+_Flags]&1) px=x+xg-px; else px+=x-xg;
      if (mem[id+_Flags]&2) py=y+yg-py; else py+=y-yg;
    }
    if (mem[id+_Resolution]>0) {
      px*=mem[id+_Resolution];
      py*=mem[id+_Resolution];
    } mem[dx]=px; mem[dy]=py;
  } else e(e133);
}

//════════════════════════════════════════════════════════════════════════════
//      Get_joy_button(button 0..3)
//════════════════════════════════════════════════════════════════════════════

#define  GAME_PORT   0x201
#define  TIMER_PORT  0x40
#define  TIME_OUT 2000

void get_joy_button(void) {
   if(opstack[sp]<0 || opstack[sp]>3) { opstack[sp]=0; e(e134); return; }
#ifdef DOS
   if(inp(GAME_PORT)&(1<<(4+opstack[sp]))) 
	opstack[sp]=0; 
	else 
#endif
   opstack[sp]=1;
}

//════════════════════════════════════════════════════════════════════════════
//      Get_joy_position(axis 0..3)
//════════════════════════════════════════════════════════════════════════════

int axis_filtered[4]={-1,-1,-1,-1};

void get_joy_position(void) {
   if(opstack[sp]<0 || opstack[sp]>3) { opstack[sp]=0; e(e134); return; }
   else opstack[sp]=joy_position(opstack[sp]);
}

int joy_position(int axis) {
#ifdef DOS
   unsigned start,finish,result;
   int i,mask=1<<axis;

   _disable();
   outp(TIMER_PORT+3,0);
   start=inp(TIMER_PORT); start+=inp(TIMER_PORT)<<8;
   outp(GAME_PORT,0);
   for(i=0;i<TIME_OUT;i++) if((inp(GAME_PORT)&mask)==0) break;
   if(i==TIME_OUT) { _enable(); joy_timeout++; return(0); } else joy_timeout=0;
   outp(TIMER_PORT+3,0);
   finish=inp(TIMER_PORT); finish+=inp(TIMER_PORT)<<8;
   _enable();

   if(start>=finish) result=start-finish; else result=0xffff-finish+start;
   for(i=0;i<TIME_OUT/2;i++) if((inp(GAME_PORT)&0x0f)==0) break;
   result=((result&0x1ff0)>>4)*100;

   if (axis_filtered[axis]==-1) axis_filtered[axis]=result; else {
      if (result>0 && result<25600) {
        if (joy_filter<0) joy_filter=0;
        else if (joy_filter>100) joy_filter=100;
        axis_filtered[axis]=(result*(100-joy_filter)+axis_filtered[axis]*joy_filter)/100;
      } result=axis_filtered[axis];
   } return(result/100);
#endif
printf("get joy pos\n");
return(0);
}

//════════════════════════════════════════════════════════════════════════════
//      Read_joy() - Joystick reading with auto-calibration - INTERNAL
//════════════════════════════════════════════════════════════════════════════

int joy_cx=0,joy_cy=0,joy_x0,joy_x1,joy_y0,joy_y1,init_joy=0;

void read_joy(void) {
#ifdef DOS
  int n,x,y;
  n=inp(GAME_PORT);
  if(n&16) joy->button1=0; else joy->button1=1;
  if(n&32) joy->button2=0; else joy->button2=1;
  if(n&64) joy->button3=0; else joy->button3=1;
  if(n&128) joy->button4=0; else joy->button4=1;

  x=joy_position(0); y=joy_position(1);

  if (init_joy<=10) {

      if (x==0 || y==0) return; // Timeouts are not taken into account

      if (init_joy<10) {
        joy_cx+=x; joy_cy+=y;
      } else {
        joy_cx/=10; joy_cy/=10;
        joy_x0=joy_cx-16; joy_x1=joy_cx+16; joy_y0=joy_cy-16; joy_y1=joy_cy+16;
      } init_joy++; joy->left=0; joy->right=0; return;

  } else {

    if (x<joy_x0) {
      joy_x0=x;
      if (joy_x1<joy_cx+((joy_cx-x)*8)/10) joy_x1=joy_cx+((joy_cx-x)*8)/10;
    } else if (x>joy_x1) {
      joy_x1=x;
      if (joy_x0>joy_cx+((joy_cx-x)*8)/10) joy_x0=joy_cx+((joy_cx-x)*8)/10;
    }
    if (y<joy_y0) {
      joy_y0=y;
      if (joy_y1<joy_cy+((joy_cy-y)*8)/10) joy_y1=joy_cy+((joy_cy-y)*8)/10;
    } else if (y>joy_y1) {
      joy_y1=y;
      if (joy_y0>joy_cy+((joy_cy-y)*8)/10) joy_y0=joy_cy+((joy_cy-y)*8)/10;
    }

  }

  if (x>(joy_x0*2+joy_x1*3)/5) {
    joy->left=0; joy->right=1;
  } else if (x<(joy_x0*3+joy_x1*2)/5) {
    joy->left=1; joy->right=0;
  } else {
    joy->left=0; joy->right=0;
  }
  if (y>(joy_y0*2+joy_y1*3)/5) {
    joy->up=0; joy->down=1;
  } else if (y<(joy_y0*3+joy_y1*2)/5) {
    joy->up=1; joy->down=0;
  } else {
    joy->up=0; joy->down=0;
  }
#endif
}

//════════════════════════════════════════════════════════════════════════════
//      Convert_palette(file,graph,&new_palette)
//════════════════════════════════════════════════════════════════════════════

void convert_palette(void) {
  int file,graph,pal_ofs;
  int *ptr,n;
  byte *si;

  pal_ofs=opstack[sp--]; graph=opstack[sp--]; file=opstack[sp];

  if (pal_ofs<header_len || pal_ofs+256>=imem_max) { e(e136); return; }
  if (file<0 || file>max_fpgs) { e(e109); return; }
  if (file) max_grf=1000; else max_grf=2000;
  if (graph<=0 || graph>=max_grf) { e(e110); return; }
  if (g[file].grf==NULL) { e(e111); return; }
  if ((ptr=g[file].grf[graph])==NULL) { e(e121); return; }

  n=ptr[13]*ptr[14]; si=(byte*)ptr+64+ptr[15]*4;
  do { *si=(byte)mem[pal_ofs+*si]; si++; } while (--n);
}

//════════════════════════════════════════════════════════════════════════════
//      Reset_sound()
//════════════════════════════════════════════════════════════════════════════

void EndSound2(void);
int InitSound2(int Card,int Port,int Irq,int Dma,int Dma2,int master,int sound_fx,int cd_audio);

void reset_sound(void) {
#ifdef DOS
  EndSound2();
  InitSound2(setup->card,setup->port,setup->irq,setup->dma,setup->dma2,setup->master,setup->sound_fx,setup->cd_audio);
#endif
  opstack[++sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Set_volume()
//════════════════════════════════════════════════════════════════════════════

void SetMasterVolume(word);
void SetVocVolume(word);
void SetCDVolume(word);

void set_volume(void) {
  if (setup->master<0) setup->master=0;
  if (setup->master>15) setup->master=15;
  if (setup->sound_fx<0) setup->sound_fx=0;
  if (setup->sound_fx>15) setup->sound_fx=15;
  if (setup->cd_audio<0) setup->cd_audio=0;
  if (setup->cd_audio>15) setup->cd_audio=15;
#ifdef DOS
  SetMasterVolume(setup->master);
  SetVocVolume(setup->sound_fx);
  SetCDVolume(setup->cd_audio);
#endif
  opstack[++sp]=0;
}

//════════════════════════════════════════════════════════════════════════════
//      Set_color(color,r,g,b)
//════════════════════════════════════════════════════════════════════════════

void set_color(void) {
  int color,r,g,b;

  b=abs(opstack[sp--])%64;
  g=abs(opstack[sp--])%64;
  r=abs(opstack[sp--])%64;
  color=abs(opstack[sp])%256;

  palette[color*3]=r;
  palette[color*3+1]=g;
  palette[color*3+2]=b;

  if (!activate_palette) activate_palette=1;
}

#ifdef NETLIB
//════════════════════════════════════════════════════════════════════════════
//      Net_init_ipx(socket, players, timeout)
//════════════════════════════════════════════════════════════════════════════

void _net_init_ipx(void) { // Careful, emit the errors, e(...)
  int s,j,t;
  int old_clock=get_clock();

  t=opstack[sp--];
  j=opstack[sp--];
  s=opstack[sp];

  if (t<1 || t>60) { e(e148); return; } // Timeout limits
  if (j<2 || j>8) { e(e149); return; }  // Player limits
  s^=113838; // To avoid conflicts as much as possible

  opstack[sp]=net_init_ipx(s,j,t);

  clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Net_init_modem(port,speed,dial,init_str,call_str,phone_str,timeout)
//════════════════════════════════════════════════════════════════════════════

void _net_init_modem(void) {
  int old_clock=get_clock();

  sp-=6;
  opstack[sp]=-1; // WARNING!!! **************************************************

  clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Net_init_serial(port, baud_rate, timeout_seconds)
//════════════════════════════════════════════════════════════════════════════

void _net_init_serial(void) {
  int old_clock=get_clock();

  sp-=2;
  opstack[sp]=-1; // WARNING!!! **************************************************

  clock_ticks=old_clock;
}

//════════════════════════════════════════════════════════════════════════════
//      Net_send(data offset, length)
//════════════════════════════════════════════════════════════════════════════

void _net_send(void) {
  int d,l;

  l=opstack[sp--];
  d=opstack[sp];

  if (d<header_len || d+l>id_init) { e(e150); return; } // GLOBAL only

  net_send(d,(char*)&mem[d],l*4);
}

//════════════════════════════════════════════════════════════════════════════
//    Net_assign(data offset, value);
//════════════════════════════════════════════════════════════════════════════

void _net_assign(void) {
  int off,val;

  val=opstack[sp--];
  off=opstack[sp];

  if (off<header_len || off>=id_init) { e(e150); return; } // GLOBAL only

  net_send(off,(char*)&val,4);
  net_send(off,(char*)&val,4);
}

//=============================================================================
// Function executed when the server receives a packet
//=============================================================================

void MAINSRV_Packet(WORD User,WORD Command,BYTE *Buffer,WORD Len) {
  User=User;
  net_send(Command,Buffer,Len);
  memcpy(&mem[Command],Buffer,Len);
}

//=============================================================================
// Function executed when the node receives a packet
//=============================================================================

void MAINNOD_Packet(WORD User,WORD Command,BYTE *Buffer,WORD Len) {
  User=User;
  memcpy(&mem[Command],Buffer,Len);
}

//════════════════════════════════════════════════════════════════════════════
#endif
