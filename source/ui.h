#pragma once
#include "font.h"
#include "frames.h"
#define RGB(r,g,b) (0x8000|((r)>>3)|(((g)>>3)<<5)|(((b)>>3)<<10))
enum {paper=RGB(246,246,241),ink=RGB(34,48,55),muted=RGB(76,94,99),
      teal=RGB(16,103,104),mint=RGB(208,234,226),line=RGB(214,221,218),
      coral=RGB(187,75,47),night=RGB(23,33,41),light=RGB(156,212,201)};
static unsigned short panel[192][256],screen[192][256];
static void rect(int x,int y,int w,int h,int c){
    for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)panel[j][i]=c;
}
static int width(const char *s){
    int w=0;
    while(*s){unsigned char b=*s++;if(b<128)w+=6;else if(b>=192)w+=12;}
    return w;
}
static void label(int x,int y,const char *s,int color){
    const unsigned char *p=(const unsigned char*)s;
    while(*p){
        unsigned c=*p++;
        if(c>=192){
            int more=c>=224?2:1;c&=more==2?15:31;
            while(more-- && *p)c=(c<<6)|(*p++&63);
        }
        if(c!=' '){
            unsigned lo=0,hi=sizeof glyphs/sizeof glyphs[0];
            while(lo<hi){unsigned m=(lo+hi)/2;if(glyphs[m].code<c)lo=m+1;else hi=m;}
            if(lo<sizeof glyphs/sizeof glyphs[0]&&glyphs[lo].code==c)
                for(int j=0;j<14;j++)for(int i=0;i<12;i++)
                    if((glyphs[lo].rows[j]>>i)&1)panel[y+j][x+i]=color;
        }
        x+=c<128?6:12;
    }
}
static void header(const char *name,const char *sub){
    rect(0,0,256,192,paper);
    for(int i=0;i<3;i++)for(int j=0;j<7;j++)rect(10+i*5-j/2,8+j,3,1,i==2?coral:i?teal:muted);
    label(31,4,name,ink); label(246-width(sub),4,sub,muted);
    rect(8,22,240,1,line);
}
static void item(int y,const char *key,const char *v,int selected,int dirty){
    if(selected){rect(6,y,244,18,mint);rect(6,y,3,18,teal);}
    label(14,y+2,key,selected?teal:ink);
    label(240-width(v),y+2,v,selected?teal:muted);
    if(dirty)rect(244,y+7,4,4,coral);
}
static void footer(const char *msg,int confirm,const char *keys){
    rect(0,155,256,18,confirm?coral:teal);
    label(10,157,msg,paper);
    label(10,175,confirm?"A 确认保存      B 取消":keys,ink);
}
static const unsigned char *current;
static const char *current_title;
static int slot,slots;
static void preview(int n,int pico){
    (void)n;
    const unsigned char *b=pico?frames[0]:current;
    if(!b)memset(panel,0,sizeof panel);
    else
    for(int y=0;y<192;y++)for(int x=0;x<256;x++){
        const unsigned char *p=b+54+4*b[1078+256*(191-y)+x];
        panel[y][x]=RGB(p[2],p[1],p[0]);
    }
    rect(8,16,240,160,night);
    for(int i=0;i<3;i++)for(int j=0;j<12;j++)rect(118+i*10-j/2,51+j,6,1,i==2?RGB(239,150,104):i?light:muted);
    label(107,72,"GBA HUB",paper);
    const char *title=pico?"默认运行器":current_title;
    label(128-width(title)/2,96,title,light);
    const char *hint=pico?"仅修改烧录卡上的启动关联":"边框预览  240 x 160";
    label(128-width(hint)/2,129,hint,paper);
    memcpy(screen,panel,sizeof panel);
}
static void settings(int row,int vol,int ini,int sel,int valid,const int *values,int dirty,int confirm,const char *status){
    (void)sel;
    const char *keys[]={"显示屏幕","色彩校正","跳过 GBA 标志","边框模式"};
    const char *colors[]={"GB Micro","初代 GBA","亮屏 GBA SP"};
    const char *mode[]={"统一","关闭","按游戏"};
    if(row==3||row==4){
        memcpy(panel,screen,sizeof panel);
        rect(8,110,240,58,night);
        if(row==3){
            label(18,114,"模拟原机屏幕色彩",light);
            label(18,132,ini?"开：校正  关：不校正":"选择不同原机屏幕风格",paper);
            label(18,150,"实际效果请在游戏内查看",paper);
        }else{
            label(18,114,"仅跳过 GBA BIOS 标志",light);
            label(18,132,"不跳过 Runner 启动标志",paper);
            label(18,150,"个别游戏配置可能覆盖",paper);
        }
        memcpy(screen,panel,sizeof panel);
    }
    header("GBA HUB   设置","PEARL  0.6");
    item(25,"存储卡",vol?"主机 SD 卡":"烧录卡",row==0,0);
    item(43,"编辑配置",ini?"GBARunner2":"GBARunner3",row==1,0);
    for(int i=0;i<4;i++){
        int v=values[i];
        const char *s=v<0?"--":i==0?(v?"下屏":"上屏"):ini||i==2?(v?"开":"关"):i==1?colors[v]:mode[v];
        item(61+18*i,keys[i],s,row==2+i,dirty&&row==2+i);
    }
    if(!ini){
        char border[40];
        snprintf(border,sizeof border,"%s  %02d/%02d",current_title,slot,slots);
        item(133,"选择边框",border,row==6,0);
    }
    footer(!valid&&!confirm?"配置未找到或格式不支持":status,confirm,row==6?"左右预览  A 应用  Y 管理  B 退出":vol?"左右调整   A 保存   B 退出":"A 保存   B 退出   X 默认运行器");
}
static void picopage(int active,int sel,int confirm,const char *msg,const int *found){
    const char *r[]={"Runner3","Runner2 ARM9","Runner2 ARM7"};
    header("默认运行器","DSpico");
    label(12,31,"当前",muted);label(57,31,active<0?"无法识别":r[active],ink);
    for(int j=0;j<3;j++)item(53+j*22,r[j],found[j]?"已找到":"未找到",sel==j,0);
    label(12,126,"保存后请重新启动 Pico 菜单",muted);
    footer(msg,confirm,"上下选择   A 切换   B 返回");
}

static void library_page(int hidden,int custom,int n,int size,int confirm,const char *msg,int vol){
    header("边框管理",vol?"主机 SD 卡":"烧录卡");
    char num[24];snprintf(num,sizeof num,"%02d / %02d",n,size);
    item(30,"全部边框",num,0,0);
    item(51,custom?"自定义":"内置",current_title,1,0);
    item(72,"列表状态",hidden?(custom?"回收站":"已隐藏"):"可选",0,0);
    label(12,98,"添加图片  /_gba/skins/",muted);
    label(12,116,"256 x 192   8 位 BMP",muted);
    label(12,134,"移除不影响已应用的边框",muted);
    footer(msg,0,confirm?"A 确认    B 取消":hidden?"左右选择  A 恢复  B 返回":custom?"左右选择  A 删除  B 返回":"左右选择  A 隐藏  B 返回");
}
