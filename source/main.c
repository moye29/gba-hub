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
#include "ui.h"
static unsigned short *lower;
static void show(void){
    swiWaitForVBlank();
    memcpy(VRAM_A,screen,sizeof screen);
    memcpy(lower,panel,sizeof panel);
}
static void pico_menu(void){
    int active=read_route(),sel=active>=0?active:0,confirm=0;
    const char *msg="按两次 A 应用";
    for(;;){
        int found[3]={present(0),present(1),present(2)};
        preview(0,1);
        picopage(active,sel,confirm,msg,found);
        show();
        unsigned k;
        do{swiWaitForVBlank();scanKeys();k=keysDown();}while(!k);
        if(confirm){
            confirm=0;
            if((k&KEY_A)&&!(k&KEY_B)){
                msg=set_route(sel)?"已保存并校验":"保存失败，请检查文件";
                active=read_route();
            }else msg="已取消";
        }else if(k&KEY_B)return;
        else if(k&(KEY_UP|KEY_DOWN)){
            sel=(sel+(k&KEY_UP?2:1))%3;msg="按两次 A 应用";
        }else if(k&KEY_A){
            if(active<0||!present(sel))msg="无法使用，请检查文件";
            else if(sel==active)msg="已是当前运行器";
            else{confirm=1;msg="确认切换默认运行器？";}
        }
    }
}
int main(void){
    lcdMainOnTop();
    videoSetModeSub(MODE_5_2D);
    vramSetBankC(VRAM_C_SUB_BG);
    lower=bgGetGfxPtr(bgInitSub(3,BgType_Bmp16,BgSize_B16_256x256,0,0));
    videoSetMode(MODE_FB0);vramSetBankA(VRAM_A_LCD);
    int mounted=fatInitDefault();
    int vol=0,ini=0,row=0,sel=0,confirm=0,value[4]={0};
    const char *status="上下选项，左右调整";
    const char *drive[]={"fat:/","sd:/"};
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
        preview(sel,0);
        int dirty=row>=2&&row<=5&&valid&&field[row-2].value!=value[row-2];
        settings(row,vol,ini,sel,valid,value,dirty,confirm,status);
        show();
        unsigned key;
        do{swiWaitForVBlank();scanKeys();key=keysDown();}while(!key);
        if(confirm){
            confirm=0;
            if(!(key&KEY_A)||(key&KEY_B)){status="已取消";reload=1;continue;}
            int ok=same(cfg,raw,strlen(raw));
            if(row==6)ok=ok&&savefile(bmp,frames[sel],sizeof frames[0]);
            else ok=ok&&change(ini,row-2,value[row-2])&&savefile(cfg,edited,strlen(edited));
            status=ok?"已保存并校验":"保存失败，请检查文件";
            reload=1;continue;
        }
        if(key&KEY_B)return 0;
        if((key&KEY_X)&&!vol&&mounted){pico_menu();reload=1;status="已重新读取配置";continue;}
        if(key&(KEY_UP|KEY_DOWN)){
            int end=ini?6:7;
            row=(row+(key&KEY_UP?end-1:1))%end;
            reload=1;status="左右调整，按 A 保存当前项";continue;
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
            status="左右调整，按 A 保存当前项";continue;
        }
        if(key&KEY_A){
            if(row<2||!valid){status="请选择要修改的配置项";continue;}
            if(row==6&&field[3].value!=0){status="请先将边框模式保存为统一";continue;}
            if(row!=6&&value[row-2]<0){status="不支持此项";continue;}
            confirm=1;status=row==6?"确认替换边框图片？":"确认保存当前项？";
        }
    }
}


