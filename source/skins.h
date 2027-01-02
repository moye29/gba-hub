#pragma once
#include <dirent.h>
#include <strings.h>
#include "storage.h"

#define MAX_SKINS (FRAME_COUNT+64)
typedef struct {char file[128],title[21];int hidden;} Skin;
static Skin skins[MAX_SKINS];
static int total,visible,skipped;
static char home[40];
static unsigned char external[50230];
static int loaded=-1;
static void location(char *p,int k){
    if(k<FRAME_COUNT)snprintf(p,192,"%s/%s.hide",home,names[k]);
    else snprintf(p,192,"%s/%s",home,skins[k].file);
}
static int accessible(const char *p){
    struct stat st;
    return !stat(p,&st)&&S_ISREG(st.st_mode);
}
static int byname(const void *a,const void *b){
    const Skin *x=a,*y=b;
    int r=strcasecmp(x->file,y->file);
    return r?r:x->hidden-y->hidden;
}
static void discover(const char *drive){
    total=FRAME_COUNT; visible=0; skipped=0; loaded=-1;
    snprintf(home,sizeof home,"%s_gba/skins",drive);
    char p[192];
    for(int k=0;k<FRAME_COUNT;k++){
        strcpy(skins[k].title,names[k]);
        location(p,k);
        skins[k].hidden=accessible(p);
    }
    DIR *d=opendir(home);
    if(d){
        struct dirent *e;
        while((e=readdir(d))){
            const char *s=e->d_name;
            size_t len=strlen(s);
            if(len<=4||s[0]=='.'||strcasecmp(s+len-4,".bmp"))continue;
            if(total>=MAX_SKINS||len>=128||strpbrk(s,"/\\:")){skipped++;continue;}
            Skin *t=skins+total;
            memcpy(t->file,s,len+1);t->hidden=0;
            location(p,total);
            if(!accessible(p)){skipped++;continue;}
            total++;
        }
        closedir(d);
    }
    qsort(skins+FRAME_COUNT,total-FRAME_COUNT,sizeof(Skin),byname);
    for(int k=0;k<total;k++){
        if(!skins[k].hidden)visible++;
        if(k<FRAME_COUNT)continue;
        Skin *t=skins+k;
        size_t n=strlen(t->file)-4;
        int plain=n<=16;
        for(size_t j=0;j<n;j++)if((unsigned char)t->file[j]<32||(unsigned char)t->file[j]>126)plain=0;
        if(plain){memcpy(t->title,t->file,n);t->title[n]=0;}
        else snprintf(t->title,sizeof t->title,"Custom-%02u",(unsigned)(k-FRAME_COUNT+1));
    }
}
static int step_skin(int from,int dir){
    if(!visible)return -1;
    do{from=(from+total+dir)%total;}while(skins[from].hidden);
    return from;
}
static int position(int k){
    int n=0;for(int j=0;j<=k;j++)if(!skins[j].hidden)n++;
    return n;
}
static unsigned dword(const unsigned char *p){
    return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;
}
static const unsigned char *picture(int k){
    if(k<0||k>=total)return NULL;
    if(k<FRAME_COUNT)return frames[k];
    if(loaded==k)return external;
    loaded=-1;
    char p[192];location(p,k);
    FILE *f=fopen(p,"rb");if(!f)return NULL;
    unsigned char *b=external;
    int ok=fread(b,1,sizeof external,f)==sizeof external&&fgetc(f)==EOF&&!ferror(f);
    if(fclose(f)||!ok||memcmp(b,"BM",2)||dword(b+2)!=sizeof external||
       dword(b+10)!=1078||dword(b+14)!=40||dword(b+18)!=256||dword(b+22)!=192||
       dword(b+26)!=0x80001||dword(b+30)!=0||(dword(b+46)&&dword(b+46)!=256))return NULL;
    for(int y=16;y<176;y++)memset(b+1078+y*256+8,0,240);
    loaded=k;return b;
}
// The applied BMP is the identity. Never persist a list index or write on entry.
static int initial_skin(const char *path){
    int fallback=step_skin(-1,1);
    if(!visible)return fallback;
    FILE *f=fopen(path,"rb");
    if(!f)return fallback;
    unsigned char *applied=malloc(sizeof frames[0]);
    int ok=applied&&fread(applied,1,sizeof frames[0],f)==sizeof frames[0]
           &&fgetc(f)==EOF&&!ferror(f);
    if(fclose(f))ok=0;
    if(ok){
        for(int k=0;k<total;k++){
            if(skins[k].hidden)continue;
            const unsigned char *b=picture(k);
            if(b&&!memcmp(applied,b,sizeof frames[0])){
                fallback=k;
                break;
            }
        }
    }
    free(applied);
    return fallback;
}
static int set_hidden(int k){
    if(k<0||k>=FRAME_COUNT)return 0;
    char a[192];
    if(mkdir(home,0777)&&errno!=EEXIST)return 0;
    Skin *s=&skins[k];
    location(a,k);
    const char mark[]="GBAHub 1";
    if(s->hidden){
        if(!same(a,mark,sizeof mark)||remove(a))return 0;
    }else if(!missing(a)||!savefile(a,mark,sizeof mark))return 0;
    visible+=s->hidden?1:-1;
    s->hidden^=1;loaded=-1;return 1;
}
static int delete_custom(int k){
    if(k<FRAME_COUNT||k>=total)return 0;
    char path[192];location(path,k);
    if(!accessible(path)||remove(path))return 0;
    total--;visible--;loaded=-1;
    memmove(&skins[k],&skins[k+1],(total-k)*sizeof(Skin));
    return 1;
}
