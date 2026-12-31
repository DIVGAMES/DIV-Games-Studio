#include <stdio.h>
#include "recorder.h"
#include "global.h"

byte *MyCopy;
byte DacCopy[768];
FILE *RecFile;
char CHUNK;
int InitRecorder=0;

int LookForDifferences(byte *NewScreen)
{
int x,Dif=0;
        for(x=0;x<64000;x++)
                if((MyCopy[x]^=NewScreen[x]))         
                        Dif=1;
return(Dif);
}

char *CmpOFF(char *Buffer,int *OffsetLength)
{
int x,rep,LastOff,cnt=0;
byte *cbuffer=(byte *)malloc(*OffsetLength*2);

        for(x=0;x<*OffsetLength;x++)
                if(Buffer[x])
                {
                        LastOff=x;
                        cbuffer[cnt++]=LastOff%256;
                        cbuffer[cnt++]=LastOff/256;
                        rep=0;
                        while(Buffer[x] || Buffer[x+1]|| Buffer[x+2] )
                        {
                                rep++;
                                if(rep==255)
                                        break;
                                x++;
                        }
                        cbuffer[cnt++]=rep;
                        memcpy(&cbuffer[cnt],Buffer+LastOff,rep);
                        cnt+=rep;
                }
        *OffsetLength=cnt;
return((char *)cbuffer);
}

char *CmpRLE(char *pVideoMem,int *RLELength)
{
char CurrentPixel;
char cntPixel=0;
int ptr=0,cptr=0;
byte *cbuffer=(byte *)malloc(*RLELength*2);

        CurrentPixel=pVideoMem[ptr];
        while (ptr < *RLELength)
	{
                while((pVideoMem[ptr]==CurrentPixel) && (ptr<*RLELength))
		{
			cntPixel++;
			ptr++;
			if(cntPixel==63)
				break;
		}
		if(cntPixel==1)
		{
                        if(CurrentPixel>63)
                                cbuffer[cptr++] = 193;
                        cbuffer[cptr++] = CurrentPixel;
		}
		else
		{
                        cbuffer[cptr++] = 192+cntPixel;                        
			cbuffer[cptr++] = CurrentPixel;
		}
                CurrentPixel=pVideoMem[ptr];
		cntPixel=0;
	}        
        *RLELength=cptr;
return((char *)cbuffer);
}

void CompressFrameAndSave()
{
byte *BuffOff;
byte *BuffRLE;
int OffsetLength=64000,RLELength=64000;

        BuffOff=(byte *)CmpOFF((char *)MyCopy,&OffsetLength);
        BuffRLE=(byte *)CmpRLE((char *)MyCopy,&RLELength);
        
        if(OffsetLength<RLELength)
        {
                CHUNK=INIT_FRAME;
                fwrite(&CHUNK,1,1,RecFile);
                CHUNK=CMP_OFF;
                fwrite(&CHUNK,1,1,RecFile);
                fwrite(&OffsetLength,1,4,RecFile);
                _ffwrite(BuffOff,OffsetLength,RecFile);
        }
        else
        {
                CHUNK=INIT_FRAME;
                fwrite(&CHUNK,1,1,RecFile);
                CHUNK=CMP_RLE;
                fwrite(&CHUNK,1,1,RecFile);                
                fwrite(&RLELength,1,4,RecFile);
                _ffwrite(BuffRLE,RLELength,RecFile);
        }
        free(BuffOff);
        free(BuffRLE);
}

void RegScreen(unsigned char *NewScreen)
{
        if(!InitRecorder)
        {
                InitRecorder=1;
                MyCopy=(byte *)malloc(64004);
                memset(MyCopy,0,64004);
                RecFile=fopen("GRABADOR.SSN","wb");
                WriteDac(dac);
                memcpy(MyCopy,NewScreen,64000);
                CompressFrameAndSave();
        }
        else
        {
                if(LookForDifferences(NewScreen))
                        CompressFrameAndSave();                
                memcpy(MyCopy,NewScreen,64000);
        }
}

void EndRecorder()
{
        CHUNK=END_ANIM;
        fwrite(&CHUNK,1,1,RecFile);
        fclose(RecFile);
        free(MyCopy);
}

void WriteDac(byte *dac)
{
int x;
       if(InitRecorder)
        for(x=0;x<768;x++)
                if(DacCopy[x]!=dac[x])
                {
                        CHUNK=SET_PALETTE;
                        fwrite(&CHUNK,1,1,RecFile);
                        fwrite(dac,768,1,RecFile);
                        memcpy(DacCopy,dac,768);
                        return;
                }
}

void WriteMouseKey(char bMouseKey)
{
        if(InitRecorder)
        {
                CHUNK=MOUSE_KEY;
                fwrite(&CHUNK,1,1,RecFile);
                fwrite(&bMouseKey,1,1,RecFile);
        }
}
