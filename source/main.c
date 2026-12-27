#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "device.h"
#include "migration.h"
#include "return.h"

// SD-only VRAM handoff as in Hall, based on Chishm and WinterMute's
// nds_loader_arm9 (GPL v2+). Menu launches retain the host's exit stub.
static void return_hall(const char *state){
    static uint32_t code[LOADER_BYTES/4];
    struct stat st;
    if(!isDSiMode()||stat(HALL_APP,&st)||st.st_ino<2||!executable(HALL_APP))return;
    FILE *fp=fopen(HALL_APP,"rb");
    if(!fp)return;
    int ok=hall_loader(fp,code);
    if(fclose(fp)||!ok)return;
    unsigned char args[96]=HALL_APP;
    size_t n=sizeof HALL_APP+strlen(state)+1;
    if(n>=sizeof args)return;
    memcpy(args+sizeof HALL_APP,state,strlen(state)+1);
    irqDisable(IRQ_ALL);
    vramSetBankC(VRAM_C_LCD);
    volatile uint32_t *p=(volatile uint32_t*)0x06840000;
    for(unsigned i=0;i<0x6488/4;i++)p[i]=i<LOADER_BYTES/4?code[i]:0;
    p[1]=st.st_ino;p[2]=1;p[3]=1;p[4]=0x6488;p[5]=n;p[7]=1;p[8]=1;
    volatile uint16_t *a=(volatile uint16_t*)0x06846488;
    for(unsigned i=0;i<n;i+=2)a[i/2]=args[i]|(args[i+1]<<8);
    vramSetBankC(VRAM_C_ARM7_0x06000000);
    REG_EXMEMCNT|=ARM7_OWNS_ROM|ARM7_OWNS_CARD;
    *(volatile uint32_t*)0x02fffffc=0;
    *(volatile uint32_t*)0x02fffe04=0xe59ff018;
    *(volatile uint32_t*)0x02fffe24=0x02fffe04;
    DC_FlushAll();
    resetARM7(0x06000000);
    swiSoftReset();
}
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
static const char *storage_menu(int id){
    int next=submode,confirm=0;
    for(;;){
        header("存档位置","DSpico");
        item(32,"当前",submode?"saves 子目录":"游戏同目录",0,0);
        item(55,"切换到",next?"saves 子目录":"游戏同目录",1,next!=submode);
        label(12,84,"扫描本卡 GBA 游戏和存档",ink);
        label(12,104,"先备份再迁移，冲突停止",ink);
        label(12,124,"新增目录后请再次执行",muted);
        footer(confirm?"确认备份和迁移？":"仅影响本卡三个运行器",confirm,"左右选择  A 继续  B 返回");
        show();
        unsigned k;
        do{swiWaitForVBlank();scanKeys();k=keysDown();}while(!k);
        if(k&KEY_B)return "已取消";
        if(k&(KEY_LEFT|KEY_RIGHT)){next=!next;confirm=0;continue;}
        if(!(k&KEY_A))continue;
        if(!confirm){confirm=1;continue;}
        footer("处理中，请勿关机",0,"");show();
        int rc=migrate(id,next);
        return rc==1?"完成，请重开菜单":rc==2?"已切换，旧副本待核对":
          rc==-1?"存档冲突，未切换":rc==-2?"运行器版本不匹配":
          rc==-3?"路径或扫描异常":rc==-4?"请检查设置和备份":"失败，原存档已保留";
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
        header("GBA HUB","PEARL  0.9");
        label(12,68,"无法确认启动卡，已停止写入",ink);
        label(12,92,"请从目标卡菜单直接启动",muted);
        footer("按 B 退出",0,"");
        show();
        do{swiWaitForVBlank();scanKeys();}while(!(keysDown()&KEY_B));
        return 0;
    }
    char state[40];
    int from_hall=hall_request(vol,argc,argv,state);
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
            if(from_hall){
                do{swiWaitForVBlank();scanKeys();}while(keysHeld()&KEY_B);
                return_hall(state);
                from_hall=0;
                status="大厅不可用，再按 B 退出";
                continue;
            }
            swiWaitForVBlank();
            memset(VRAM_A,0,sizeof screen);
            memset(lower,0,sizeof panel);
            swiWaitForVBlank();
            return 0;
        }
        if(!vol&&active>=0&&(key&KEY_X)){
            status=storage_menu(active);
            active=read_route();candidate=active<0?0:active;
            row=1;ini=active>0;reload=1;continue;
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
                int ok=vol?switch_sd(active,candidate):((!submode||compatible(candidate,1))&&set_route(candidate));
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
