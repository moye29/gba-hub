#pragma once
#include "storage.h"
#define PICO_CFG "fat:/_pico/settings.json"
static const char *routes[]={"/_gba/GBARunner3.nds","/_nds/GBARunner2_arm9dldi_ds.nds","/_nds/GBARunner2_arm7dldi_ds.nds"};
static const char *subroutes[]={"/_gba/hub09/r3.nds","/_gba/hub09/r9.nds","/_gba/hub09/r7.nds"};
static int submode;
static char launcher[LIMIT+64],patch[LIMIT+64];
static int route_at,route_len,route_seen;
static char *string_end(char *p,int key){
    if(*p!='"')return NULL;
    for(p++;*p;p++){
        if(*p=='"')return p+1;
        if((unsigned char)*p<32)return NULL;
        if(*p=='\\'){
            if(key||!p[1]||!strchr("\"\\/bfnrtu",p[1]))return NULL;
            if(*++p=='u')for(int i=0;i<4;i++)if(!isxdigit((unsigned char)*++p))return NULL;
        }
    }
    return NULL;
}
static char *scan_json(char *p,int depth,int step){
    static const char *keys[]={"\"fileAssociations\"","\"gba\"","\"appPath\""};
    if(depth>12)return NULL;
    if(step==3){
        char *e=string_end(p,1);
        if(!e)return NULL;
        route_at=(int)(p+1-launcher); route_len=(int)(e-p-2);
        return e;
    }
    if(step>=0&&*p!='{')return NULL;
    if(*p=='"')return string_end(p,0);
    if(*p=='{'||*p=='['){
        char close=*p=='{'?'}':']';
        p=ws(p+1);
        if(*p==close)return p+1;
        for(;;){
            int next=-1;
            if(close=='}'){
                char *end=string_end(p,1);if(!end)return NULL;
                if(step>=0&&!strncmp(p,keys[step],strlen(keys[step]))){
                    if(route_seen&(1<<step))return NULL;
                    route_seen|=1<<step;next=step+1;
                }
                p=ws(end);if(*p!=':')return NULL;
                p=ws(p+1);
            }
            p=scan_json(p,depth+1,next);if(!p)return NULL;
            p=ws(p);if(*p==close)return p+1;
            if(*p!=',')return NULL;
            p=ws(p+1);
        }
    }
    if(!strncmp(p,"true",4)||!strncmp(p,"null",4))return p+4;
    if(!strncmp(p,"false",5))return p+5;
    if(*p=='-')p++;
    if(!isdigit((unsigned char)*p))return NULL;
    if(*p=='0')return p+1;
    while(isdigit((unsigned char)*p))p++;
    return p;
}
static int route(void){
    route_seen=0;
    char *e=scan_json(ws(launcher),0,0);
    if(!e||*ws(e)||route_seen!=7)return -1;
    for(int sub=0;sub<2;sub++)for(int i=0;i<3;i++){
        const char *path=sub?subroutes[i]:routes[i];
        char *a=launcher+route_at;
        int prefix=!strncmp(a,"fat:",4)?4:0;
        if((int)strlen(path)+prefix==route_len&&!memcmp(a+prefix,path,route_len-prefix)){submode=sub;return i;}
    }
    return -1;
}
static int read_route(void){
    FILE *f=fopen(PICO_CFG,"rb");if(!f)return -1;
    size_t n=fread(launcher,1,LIMIT+1,f);
    int ok=n&&n<=LIMIT&&!ferror(f)&&!memchr(launcher,0,n);
    launcher[n]=0;
    return fclose(f)==0&&ok?route():-1;
}
static unsigned le32(const unsigned char *p){
    return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;
}
static int executable(const char *file){
    unsigned char h[64];
    FILE *f=fopen(file,"rb");if(!f)return 0;
    int ok=fread(h,1,sizeof h,f)==sizeof h&&!fseek(f,0,SEEK_END);
    long n=ftell(f);fclose(f);
    if(!ok||n<512)return 0;
    for(int i=32;i<=48;i+=16){
        unsigned off=le32(h+i),size=le32(h+i+12);
        if(off<512||off>=(unsigned long)n||!size||size>(unsigned long)n-off)return 0;
    }
    return 1;
}
static int available(int id,int sub){
    char file[96];
    sprintf(file,"fat:%s",sub?subroutes[id]:routes[id]);
    return executable(file);
}
static int present(int id){return available(id,submode);}
static int set_path(int id,int sub){
    if(id<0||id>2||route()<0||!available(id,sub)||!same(PICO_CFG,launcher,strlen(launcher)))return 0;
    int prefix=!strncmp(launcher+route_at,"fat:",4)?4:0;
    memcpy(patch,launcher,route_at+prefix);
    strcpy(patch+route_at+prefix,sub?subroutes[id]:routes[id]);
    strcat(patch,launcher+route_at+route_len);
    return savefile(PICO_CFG,patch,strlen(patch))&&read_route()==id&&submode==sub;
}
static int set_route(int id){return set_path(id,submode);}
