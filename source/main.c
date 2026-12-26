#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "pico.h"
#include "ui.h"
#include "skins.h"
static unsigned short *lower;
static void show(void){
    swiWaitForVBlank();
    memcpy(VRAM_A,screen,sizeof screen);
    memcpy(lower,panel,sizeof panel);
}
static void pico_menu(void){
    int active=read_route(),sel=active>=0?active:0;
    const char *msg="按 A 应用";
    for(;;){
        int found[3]={present(0),present(1),present(2)};
        preview(0,1);
        picopage(active,sel,0,msg,found);
        show();
        unsigned k;
        do{swiWaitForVBlank();scanKeys();k=keysDown();}while(!k);
        if(k&KEY_B)return;
        else if(k&(KEY_UP|KEY_DOWN)){
            sel=(sel+(k&KEY_UP?2:1))%3;msg="按 A 应用";
        }else if(k&KEY_A){
            if(active<0||!present(sel))msg="无法使用，请检查文件";
            else if(sel==active)msg="已是当前运行器";
            else {msg=set_route(sel)?"已保存并校验":"保存失败，请检查文件";active=read_route();}
        }
    }
}
static void select_skin(int n){
    current=picture(n);
    current_title=n<0?"无边框":skins[n].title;
    slot=position(n);slots=visible;
}
static int manage(int selected,int vol){
    int n=selected<0?0:selected,confirm=0;
    const char *msg=skipped?"部分文件已跳过":"左右浏览全部边框";
    for(;;){
        select_skin(n);preview(n,0);
        library_page(skins[n].hidden,n>=FRAME_COUNT,n+1,total,confirm,
                     !confirm&&!current?"格式不支持，无法应用":msg,vol);
        show();
        unsigned k;
        do{swiWaitForVBlank();scanKeys();k=keysDown();}while(!k);
        if(confirm){
            confirm=0;
            if((k&KEY_A)&&!(k&KEY_B)){
                if(n>=FRAME_COUNT){
                    if(delete_custom(n)){
                        if(n>=total)n=total-1;
                        msg="已删除图片";
                    }else msg="删除失败，请检查文件";
                }else if(set_hidden(n))msg="已隐藏，可在此恢复";
                else msg="操作失败，检查同名文件";
            }else msg="已取消";
        }else if(k&KEY_B){
            return skins[n].hidden?step_skin(n,1):n;
        }else if(k&(KEY_LEFT|KEY_RIGHT|KEY_L|KEY_R)){
            n=(n+total+((k&(KEY_LEFT|KEY_L))?-1:1))%total;
            msg="左右浏览全部边框";
        }else if(k&KEY_A){
            if(skins[n].hidden)msg=set_hidden(n)?"已恢复":"恢复失败，检查同名文件";
            else{confirm=1;msg=n<FRAME_COUNT?"隐藏这款内置边框？":"永久删除图片？无法恢复";}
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
    int vol=0,ini=0,row=0,sel=0,value[4]={0};
    const char *status="上下选项，左右调整";
    const char *drive[]={"fat:/","sd:/"};
    char cfg[96],bmp[96];
    int reload=1,valid=0,lastvol=-1;
    while(1){
        if(reload){
            sprintf(cfg,"%s_gba/%s",drive[vol],ini?"gbarunner2.ini":"GBARunner3.json");
            sprintf(bmp,"%s_gba/border.bmp",drive[vol]);
            valid=mounted&&readconfig(cfg,ini);
            for(int i=0;i<4;i++)value[i]=valid?field[i].value:-1;
            reload=0;
        }
        if(lastvol!=vol){
            discover(drive[vol]);
            sel=step_skin(-1,1);lastvol=vol;
        }
        select_skin(sel);
        if(row==6&&!current)status=sel<0?"列表为空，按 Y 恢复":"图片格式不支持";
        preview(sel,0);
        int dirty=row>=2&&row<=5&&valid&&field[row-2].value!=value[row-2];
        settings(row,vol,ini,sel,valid,value,dirty,0,status);
        show();
        unsigned key;
        do{swiWaitForVBlank();scanKeys();key=keysDown();}while(!key);
        if(key&KEY_B){
            swiWaitForVBlank();
            memset(VRAM_A,0,sizeof screen);
            memset(lower,0,sizeof panel);
            swiWaitForVBlank();
            return 0;
        }
        if(row==6&&(key&KEY_Y)&&mounted&&valid){
            if(mkdir(home,0777)&&errno!=EEXIST){status="无法创建边框目录";continue;}
            sel=manage(sel,vol);status="左右预览，按 A 应用";continue;
        }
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
            else if(row==6)sel=step_skin(sel,dir);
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
            int ok=same(cfg,raw,strlen(raw));
            if(row==6)ok=ok&&current&&savefile(bmp,current,sizeof frames[0]);
            else ok=ok&&change(ini,row-2,value[row-2])&&savefile(cfg,edited,strlen(edited));
            status=ok?"已保存并校验":"保存失败，请检查文件";
            reload=1;
        }
    }
}


