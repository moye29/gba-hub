#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "device.h"
#include "ui.h"
#include "skins.h"
static unsigned short *lower;
static void show(void){
    swiWaitForVBlank();
    memcpy(VRAM_A,screen,sizeof screen);
    memcpy(lower,panel,sizeof panel);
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
int main(int argc,char **argv){
    lcdMainOnTop();
    videoSetModeSub(MODE_5_2D);
    vramSetBankC(VRAM_C_SUB_BG);
    lower=bgGetGfxPtr(bgInitSub(3,BgType_Bmp16,BgSize_B16_256x256,0,0));
    videoSetMode(MODE_FB0);vramSetBankA(VRAM_A_LCD);
    int mounted=fatInitDefault();
    const char *drive[]={"fat:/","sd:/"};
    struct stat st1,st2;
    int vol=mounted?origin(argc>0&&argv?argv[0]:NULL,
        !stat("fat:/_gba",&st1),!stat("sd:/_gba",&st2)):-1;
    if(vol<0){
        header("GBA HUB","PEARL  0.7");
        label(12,68,"无法确认启动卡，已停止写入",ink);
        label(12,92,"请从目标卡菜单直接启动",muted);
        footer("按 B 退出",0,"");
        show();
        do{swiWaitForVBlank();scanKeys();}while(!(keysDown()&KEY_B));
        return 0;
    }
    int active=vol?sd_active():read_route(),candidate=active<0?0:active;
    int ini=active>0,row=1,sel=0,value[4]={0};
    const char *status="左右选择运行器，按 A 保存";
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
        if(row==1&&active>=0&&candidate!=active){
            if(vol&&candidate==0&&!bios_ready())status="需要有效的 GBA BIOS";
            else if(!(vol?executable(candidate?SD_TWO:SD_OFF):present(candidate)))
                status="运行器缺失或无效";
        }
        settings(row,vol,ini,candidate,valid,value,row==1?candidate!=active:dirty,active,status);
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
        if(key&(KEY_UP|KEY_DOWN)){
            int end=ini?5:6;
            row=(row-1+(key&KEY_UP?end-1:1))%end+1;
            if(active>=0)candidate=active;
            ini=candidate>0;
            reload=1;status="左右调整，按 A 保存当前项";continue;
        }
        if(key&(KEY_L|KEY_R|KEY_LEFT|KEY_RIGHT)){
            int dir=key&(KEY_LEFT|KEY_L)?-1:1;
            if(row==1){
                int n=vol||active<0?2:3;
                candidate=(candidate+n+dir)%n;
                if(active<0){ini=candidate>0;reload=1;}
                status=active<0?"仅编辑配置，不能切换":"左右选择运行器，按 A 保存";
                continue;
            }
            else if(row==6)sel=step_skin(sel,dir);
            else if(value[row-2]>=0){
                int c=count(ini,row-2);
                value[row-2]=(value[row-2]+c+dir)%c;
            }
            status="左右调整，按 A 保存当前项";continue;
        }
        if(key&KEY_A){
            if(row==1){
                if(active<0){status="仅编辑配置，不能切换";continue;}
                if(candidate==active){status="已是当前运行器";continue;}
                int ok=vol?switch_sd(active,candidate):set_route(candidate);
                active=vol?sd_active():read_route();
                candidate=active<0?0:active;
                ini=candidate>0;reload=1;
                status=ok?"已保存，请重开游戏菜单":"切换失败，请检查文件";
                continue;
            }
            if(!valid){status="请选择要修改的配置项";continue;}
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


