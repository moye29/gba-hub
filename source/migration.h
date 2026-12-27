#pragma once
#include <dirent.h>
#include <unistd.h>
#include <strings.h>
#include "pico.h"
#define ARCHIVE "fat:/_gba/hub-backups"
typedef struct Move {struct Move *next;int had,exists;char rom[];} Move;
static Move *moves;
static int gamecount;
static char srcfile[300],dstfile[300],subdir[300],session[96],backup[128];
static unsigned char leftbuf[4096],rightbuf[4096];
static int filekind(const char *p){
    struct stat st;
    if(stat(p,&st))return errno==ENOENT?0:-1;
    return S_ISDIR(st.st_mode)?2:S_ISREG(st.st_mode)?1:-1;
}
static int transfer(const char *a,const char *b,int copy){
    if(copy&&!missing(b))return 0;
    FILE *in=fopen(a,"rb");if(!in)return 0;
    FILE *out=fopen(b,copy?"wb":"rb");
    if(!out){fclose(in);return 0;}
    int ok=1;
    for(;;){
        size_t n=fread(leftbuf,1,sizeof leftbuf,in);
        if(!n){ok=feof(in)&&!ferror(in);break;}
        if(copy?fwrite(leftbuf,1,n,out)!=n:
            (fread(rightbuf,1,n,out)!=n||memcmp(leftbuf,rightbuf,n))){ok=0;break;}
    }
    if(!copy&&(fgetc(out)!=EOF||ferror(out)))ok=0;
    if(fclose(in))ok=0;
    if(fclose(out))ok=0;
    return ok;
}
static int verified_copy(const char *a,const char *b){
    return transfer(a,b,1)&&transfer(a,b,0);
}
static int collect(const char *path,int depth){
    if(depth>16)return 0;
    DIR *dir=opendir(path);if(!dir)return 0;
    int ok=1;
    while(ok){
        errno=0;
        struct dirent *e=readdir(dir);
        if(!e){if(errno)ok=0;break;}
        const char *s=e->d_name;
        if(!strcmp(s,".")||!strcmp(s,".."))continue;
        if(!depth&&(!strcasecmp(s,"_gba")||!strcasecmp(s,"_pico")||
           !strcasecmp(s,"_nds")||!strcasecmp(s,"_PicoPan")||
           !strcasecmp(s,"SaveSync")||!strcasecmp(s,"System Volume Information")||
           !strcasecmp(s,"$RECYCLE.BIN")||!strcasecmp(s,"title")||!strcasecmp(s,"sys")))continue;
        size_t n=strlen(path)+strlen(s);
        if(n>510){ok=0;break;}
        char *p=malloc(n+2);
        if(!p){ok=0;break;}
        strcpy(p,path);strcat(p,s);
        int kind=filekind(p);
        if(kind==2){
            strcat(p,"/");
            ok=collect(p,depth+1);
        }else if(kind!=1)ok=0;
        else if(strlen(s)>4&&!strcasecmp(p+n-4,".gba")){
            if(n>245||++gamecount>2000||strchr(p,'\n')||strchr(p,'\t'))ok=0;
            else{
                Move *m=calloc(1,sizeof *m+n+1);
                if(!m)ok=0;
                else{strcpy(m->rom,p);m->next=moves;moves=m;}
            }
        }
        free(p);
    }
    return !closedir(dir)&&ok;
}
static void paths(Move *m,int sub){
    char *flat=sub?srcfile:dstfile,*nested=sub?dstfile:srcfile;
    strcpy(flat,m->rom);
    strcpy(flat+strlen(flat)-3,"sav");
    int k=(int)(strrchr(flat,'/')-flat)+1;
    memcpy(subdir,flat,k);strcpy(subdir+k,"saves");
    strcpy(nested,subdir);strcat(nested,"/");strcat(nested,flat+k);
}
static int folder_ok(const char *p){
    return filekind(p)==2||(!mkdir(p,0777)&&filekind(p)==2);
}
static int plan(int sub){
    for(Move *m=moves;m;m=m->next){
        paths(m,sub);
        int dir=filekind(subdir);
        if(dir!=0&&dir!=2)return -3;
        m->had=filekind(srcfile);m->exists=filekind(dstfile);
        if((unsigned)m->had>1||(unsigned)m->exists>1)return -3;
        if(!m->had&&!m->exists)continue;
        if(m->had&&m->exists&&!transfer(srcfile,dstfile,0))return -1;
        char other[300];strcpy(other,m->rom);
        const char *ext[]={"nds","gb","gbc"};
        for(int i=0;i<3;i++){
            strcpy(other+strlen(m->rom)-3,ext[i]);
            if(!missing(other))return -1;
        }
        for(Move *j=moves;j;j=j->next){
            if(j==m)continue;
            strcpy(other,j->rom);strcpy(other+strlen(other)-3,"sav");
            if(!strcasecmp(other,srcfile)||!strcasecmp(other,dstfile))return -1;
        }
    }
    return 1;
}
static unsigned runner_crc(const char *path){
    FILE *f=fopen(path,"rb");if(!f)return 0;
    unsigned v=0xffffffffu;
    size_t n;
    while((n=fread(leftbuf,1,sizeof leftbuf,f))!=0){
        for(size_t j=0;j<n;j++){
            v^=leftbuf[j];
            for(int k=0;k<8;k++)v=(v>>1)^((v&1)?0xedb88320u:0u);
        }
    }
    int ok=feof(f)&&!ferror(f);
    return fclose(f)||!ok?0:~v;
}
static int compatible(int id,int sub){
    static const unsigned checks[2][3]={
        {2087152549u,1430133904u,1811290622u},
        {2097667299u,1961380892u,3415984472u}
    };
    char file[96];
    snprintf(file,sizeof file,"fat:%s",sub?subroutes[id]:routes[id]);
    return available(id,sub)&&runner_crc(file)==checks[sub][id];
}
static int migrate_impl(int id,int sub){
    if(id<0||id>2||read_route()!=id)return -4;
    for(int i=0;i<3;i++)if(!available(i,sub))return -2;
#ifndef HUB_MOCK_RUNNERS
    for(int i=0;i<3;i++)if(!compatible(i,sub))return -2;
#endif
    if(!missing(PICO_CFG ".hub-new")||!missing(PICO_CFG ".hub-prev"))return -4;
    if(!collect("fat:/",0)||!gamecount)return -3;
    int rc=plan(sub);if(rc!=1)return rc;
    if(!folder_ok(ARCHIVE))return 0;
    int i;
    for(i=1;i<=9999;i++){
        snprintf(session,sizeof session,ARCHIVE "/%04d",i);
        if(missing(session))break;
    }
    if(i>9999||mkdir(session,0777))return 0;
    snprintf(backup,sizeof backup,"%s/settings.json.bak",session);
    if(!verified_copy(PICO_CFG,backup))return 0;
    char map[128];snprintf(map,sizeof map,"%s/paths.tsv",session);
    FILE *log=fopen(map,"wb");if(!log)return 0;
    int ok=1;i=0;
    for(Move *m=moves;m;m=m->next){
        if(!m->had)continue;
        paths(m,sub);
        snprintf(backup,sizeof backup,"%s/%04d.bak",session,++i);
        if(!verified_copy(srcfile,backup)||
           fprintf(log,"%04d.bak\t%s\t%s\t%d\n",i,srcfile,dstfile,m->exists)<0){ok=0;break;}
    }
    if(fclose(log)||!ok)return 0;
    for(Move *m=moves;m;m=m->next){
        paths(m,sub);
        if(sub&&!folder_ok(subdir))return 0;
        if(!m->had)continue;
        if(!m->exists){
            char tmp[320];strcpy(tmp,dstfile);strcat(tmp,".hub-new");
            if(!verified_copy(srcfile,tmp)||!missing(dstfile)||rename(tmp,dstfile))return 0;
        }
        if(!transfer(srcfile,dstfile,0))return 0;
    }
    if(!set_path(id,sub))return -4;
    if(read_route()!=id||submode!=sub)return -4;
    i=0;
    for(Move *m=moves;m;m=m->next){
        if(!m->had)continue;
        paths(m,sub);
        snprintf(backup,sizeof backup,"%s/%04d.bak",session,++i);
        if(!transfer(srcfile,backup,0)||!transfer(srcfile,dstfile,0)||remove(srcfile))return 2;
    }
    return 1;
}
static int migrate(int id,int sub){
    gamecount=0;
    int rc=migrate_impl(id,sub);
    while(moves){Move *m=moves;moves=m->next;free(m);}
    return rc;
}
