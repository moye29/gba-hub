#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "frames.h"

#include "pico.h"
static const char *names[]={"Pearl","Snow","Ivory","Silver","Ink"};
static void preview(int n){
    const unsigned char *b=frames[n];
    for(int y=0;y<192;y++)for(int x=0;x<256;x++){
        const unsigned char *p=b+54+4*b[1078+256*(191-y)+x];
        VRAM_A[y*256+x]=RGB15(p[2]>>3,p[1]>>3,p[0]>>3)|BIT(15);
    }
}

static const char *route_names[]={"Runner3","Runner2 ARM9","Runner2 ARM7"};
static void pico_menu(void){
    int active=read_route(),sel=active>=0?active:0,confirm=0;
    const char *msg="A twice to apply";
    for(;;){
        consoleClear();
        printf("\n GBA HUB   /   PICO DEFAULT\n\n fat:/_pico/settings.json\n\n");
        printf(" Current: %s\n\n",active<0?"Unsupported":route_names[active]);
        for(int j=0;j<3;j++)printf(" %c %-14s %s\n",sel==j?'>':' ',route_names[j],present(j)?"found":"missing");
        printf("\n Changes .gba association\n only. Restart Pico after.\n\n %s\n\n B %s\n",msg,confirm?"Cancel":"Back");
        unsigned k;
        do{swiWaitForVBlank();scanKeys();k=keysDown();}while(!k);
        if(confirm){
            confirm=0;
            if((k&KEY_A)&&!(k&KEY_B)){
                msg=set_route(sel)?"Saved and verified":"Blocked - check files";
                active=read_route();
            }else msg="Cancelled";
        }else if(k&KEY_B)return;
        else if(k&(KEY_UP|KEY_DOWN)){
            sel=(sel+(k&KEY_UP?2:1))%3;msg="A twice to apply";
        }else if(k&KEY_A){
            if(active<0||!present(sel))msg="Unavailable";
            else if(sel==active)msg="Already active";
            else{confirm=1;msg="A: change Pico default?";}
        }
    }
}
int main(void){
    consoleDemoInit();lcdMainOnTop();
    videoSetMode(MODE_FB0);vramSetBankA(VRAM_A_LCD);
    int mounted=fatInitDefault();
    int vol=0,ini=0,row=0,sel=0,confirm=0,value[4]={0};
    const char *status="Select card & profile";
    const char *drive[]={"fat:/","sd:/"};
    const char *label[]={"Screen","Color","Skip intro","Border"};
    char cfg[96],bmp[96];
    int reload=1,valid=0;
    while(1){
        if(reload){
            sprintf(cfg,"%s_gba/%s",drive[vol],ini?"gbarunner2.ini":"GBARunner3.json");
            sprintf(bmp,"%s_gba/border.bmp",drive[vol]);
            valid=mounted&&readconfig(cfg,ini);
            for(int i=0;i<4;i++)value[i]=valid?field[i].value:-1;
            reload=0;
        }
        preview(sel);consoleClear();
        printf("\n GBA HUB   /   PEARL   0.3\n\n");
        printf(" %c Card       %s %s\n",row==0?'>':' ',drive[vol],vol?"DSi":"Slot-1");
        printf(" %c Edit       Runner%d\n",row==1?'>':' ',ini?2:3);
        for(int i=0;i<4;i++){
            const char *s=value[i]<0?"--":choice(ini,i,value[i]);
            if(ini&&i==0&&value[i]>=0)s=value[i]?"bottom":"top";
            printf(" %c %-10s %s%s\n",row==2+i?'>':' ',label[i],s,valid&&field[i].value!=value[i]?" *":"");
        }
        if(!ini)printf(" %c BMP        %s\n",row==6?'>':' ',names[sel]);
        printf("\n %s\n %s\n\n",cfg,valid?"Profile loaded":"Missing / unsupported");
        printf(" %s\n\n",status);
        printf(" %s\n",confirm?" A Confirm     B Cancel":" Up/Down row   L/R or < >");
        printf(" A Save row    B Exit\n %s\n",vol?"Edit profile only":"X Pico default runner");
        unsigned key;
        do{swiWaitForVBlank();scanKeys();key=keysDown();}while(!key);
        if(confirm){
            confirm=0;
            if(!(key&KEY_A)||(key&KEY_B)){status="Cancelled";reload=1;continue;}
            int ok=same(cfg,raw,strlen(raw));
            if(row==6)ok=ok&&savefile(bmp,frames[sel],sizeof frames[0]);
            else ok=ok&&change(ini,row-2,value[row-2])&&savefile(cfg,edited,strlen(edited));
            status=ok?"Saved and verified":"Blocked - check files";
            reload=1;continue;
        }
        if(key&KEY_B)return 0;
        if((key&KEY_X)&&!vol&&mounted){pico_menu();reload=1;status="Profile reloaded";continue;}
        if(key&(KEY_UP|KEY_DOWN)){
            int end=ini?6:7;
            row=(row+(key&KEY_UP?end-1:1))%end;
            reload=1;status="A saves current row";continue;
        }
        if(key&(KEY_L|KEY_R|KEY_LEFT|KEY_RIGHT)){
            int dir=key&(KEY_LEFT|KEY_L)?-1:1;
            if(row==0){vol^=1;reload=1;}
            else if(row==1){ini^=1;reload=1;}
            else if(row==6)sel=(sel+5+dir)%5;
            else if(value[row-2]>=0){
                int c=count(ini,row-2);
                value[row-2]=(value[row-2]+c+dir)%c;
            }
            status="A saves current row";continue;
        }
        if(key&KEY_A){
            if(row<2||!valid){status="Choose a loaded setting";continue;}
            if(row==6&&field[3].value!=0){status="Set Border to default first";continue;}
            if(row!=6&&value[row-2]<0){status="Unsupported field";continue;}
            confirm=1;status=row==6?"Replace border.bmp?":"Save this setting?";
        }
    }
}

