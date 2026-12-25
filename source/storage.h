#pragma once
#include "config.h"
static int missing(const char *p){
    struct stat st;
    return stat(p,&st)<0 && errno==ENOENT;
}
static int same(const char *p,const void *data,size_t len){
    FILE *f=fopen(p,"rb");if(!f)return 0;
    unsigned char buf[512];
    int ok=1;
    for(size_t i=0;i<len;i+=sizeof buf){
        size_t size=len-i<sizeof buf?len-i:sizeof buf;
        if(fread(buf,1,size,f)!=size||memcmp(buf,(const char*)data+i,size)){ok=0;break;}
    }
    ok=ok&&fgetc(f)==EOF&&!ferror(f);
    return fclose(f)==0&&ok;
}
static int savefile(const char *path,const void *data,size_t n){
    char bak[128],tmp[128],prev[128];
    if(strlen(path)>110)return 0;
    sprintf(bak,"%s.hub-bak",path);
    sprintf(tmp,"%s.hub-new",path);
    sprintf(prev,"%s.hub-prev",path);
    if(!missing(tmp)||!missing(prev))return 0;
    int old=!missing(path);
    if(!old&&!missing(bak))return 0;
    if(old&&same(path,data,n))return 1;
    FILE *f=fopen(tmp,"wb");if(!f)return 0;
    int ok=fwrite(data,1,n,f)==n;
    if(fclose(f)||!ok||!same(tmp,data,n)){remove(tmp);return 0;}
    const char *saved=missing(bak)?bak:prev;
    if(old&&rename(path,saved)){remove(tmp);return 0;}
    if(rename(tmp,path)){
        if(old)rename(saved,path);
        return 0;
    }
    if(!same(path,data,n))return 0;
    if(old&&saved==prev&&remove(prev))return 0;
    return 1;
}
static int readconfig(const char *path,int ini){
    FILE *f=fopen(path,"rb");if(!f)return 0;
    size_t n=fread(raw,1,LIMIT+1,f);
    int ok=n&&n<=LIMIT&&!ferror(f)&&!memchr(raw,0,n);
    raw[n]=0;
    return fclose(f)==0&&ok&&parse(ini);
}
