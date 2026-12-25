#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "frames.h"

#define LIVE "/_gba/border.bmp"
#define BACK "/_gba/hub-old.bmp"
#define TEMP "/_gba/hub-new.tmp"
static const char *names[]={"Pearl","Snow","Ivory","Silver","Ink"};
static void preview(int n){
    const unsigned char *b=frames[n];
    for(int y=0;y<192;y++)for(int x=0;x<256;x++){
        const unsigned char *p=b+54+4*b[1078+256*(191-y)+x];
        VRAM_A[y*256+x]=RGB15(p[2]>>3,p[1]>>3,p[0]>>3)|BIT(15);
    }
}
static int absent(const char *path){
    return access(path,F_OK)!=0 && errno==ENOENT;
}
static const char *apply(int n){
    if(access("/_gba/GBARunner3.json",F_OK))return "GBARunner3.json missing";
    if(!absent(TEMP))return "Check hub-new.tmp";
    FILE *f=fopen(TEMP,"wb");
    if(!f)return "Cannot write";
    size_t size=sizeof frames[0];
    int ok=fwrite(frames[n],1,size,f)==size;
    if(fclose(f)||!ok)return "Write failed";
    f=fopen(TEMP,"rb");
    if(!f)return "Cannot verify";
    unsigned char check[512];
    for(size_t i=0;i<size;i+=sizeof check){
        size_t k=size-i>sizeof check?sizeof check:size-i;
        if(fread(check,1,k,f)!=k||memcmp(check,frames[n]+i,k)){ok=0;break;}
    }
    if(fclose(f)||!ok)return "Verification failed";
    int old=!absent(LIVE);
    if(old){
        if(!absent(BACK)){
            int known=0;
            FILE *src=fopen(LIVE,"rb");
            if(src){
                static unsigned char buf[50230];
                if(fread(buf,1,size,src)==size && fgetc(src)==EOF && !ferror(src))
                    for(int j=0;j<5;j++)if(!memcmp(buf,frames[j],size))known=1;
                fclose(src);
            }
            if(!known){remove(TEMP);return "Backup exists: check card";}
            if(remove(LIVE)){remove(TEMP);return "Cannot replace";}
        }else if(rename(LIVE,BACK)){remove(TEMP);return "Cannot back up";}
    }
    if(rename(TEMP,LIVE)){
        if(old && absent(LIVE))rename(BACK,LIVE);
        return "Check backup + temp";
    }
    return "Saved border.bmp";
}
int main(void){
    consoleDemoInit();
    lcdMainOnTop();
    videoSetMode(MODE_FB0);
    vramSetBankA(VRAM_A_LCD);
    int mounted=fatInitDefault();
    int sel=0,confirm=0;
    const char *status=mounted?"Ready":"Preview only - no storage";
    while(1){
        preview(sel);
        consoleClear();
        printf("\n  GBA HUB    /    PEARL  0.1\n\n");
        printf("  GBARunner3   240 x 160\n\n");
        for(int j=0;j<5;j++)printf("  %c  %s\n",j==sel?'>':' ',names[j]);
        printf("\n  %s\n\n",status);
        printf("  %s\n",confirm?"A Confirm   B Cancel":"D-pad Browse    A Apply");
        printf("  B Exit\n\n  Requires default border\n");
        unsigned key;
        do{swiWaitForVBlank();scanKeys();key=keysDown();}while(!key);
        if(key&KEY_B){if(!confirm)return 0;confirm=0;status="Cancelled";continue;}
        if((key&KEY_A)&&mounted){
            status=confirm?apply(sel):"Replace /_gba/border.bmp?";
            confirm=!confirm;
        }else if(key&(KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN)){
            sel=(sel+((key&(KEY_LEFT|KEY_UP))?4:1))%5;
            status=mounted?"Ready":"Preview only - no storage";
            confirm=0;
        }
    }
}
