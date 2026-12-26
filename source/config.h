#pragma once
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>
#define LIMIT 16384
static char raw[LIMIT+64],edited[LIMIT+64];
typedef struct {int start,len,value;} Field;
static Field field[4];
static const char *jsonkeys[]={"gbaScreen","gbaColorCorrection","skipBiosIntro","borderImage"};
static const char *inikeys[]={"useBottomScreen","gbaColors","skipIntro","frame"};
static const char *options[][3]={{"top","bottom"},{"Oxy001","Agb001","Ags101"},{"false","true"},{"default","none","game"}};
static const char *choice(int ini,int k,int v){
    return ini?(v?"true":"false"):options[k][v];
}
static int count(int ini,int k){return !ini&&(k==1||k==3)?3:2;}
static int mark(int ini,int k,char *a,char *b){
    Field *f=&field[k];
    if(f->len||a>=b)return 0;
    f->start=a-raw; f->len=b-a;
    for(int v=0;v<count(ini,k);v++){
        const char *s=choice(ini,k,v);
        if(strlen(s)==(size_t)f->len&&!memcmp(a,s,f->len))f->value=v;
    }
    return 1;
}
static char *ws(char *p){while(isspace((unsigned char)*p))p++;return p;}
static char *quote(char *p){
    if(*p!='"')return NULL;
    for(++p;*p;p++){
        if(*p=='"')return p+1;
        if(*p=='\\'||(unsigned char)*p<32)return NULL;
    }
    return NULL;
}
// Only accept the simple settings schema. Keep all other bytes unchanged.
static int parse(int ini){
    for(int i=0;i<4;i++)field[i]=(Field){0,0,-1};
    if(ini){
        if(strncmp(raw,"[emulation]",11)||!strchr("\r\n",raw[11]))return 0;
        int input=0;
        for(char *p=raw+11;*p;){
            p=ws(p);
            if(!*p)break;
            char *end=p+strcspn(p,"\r\n"),*eq=memchr(p,'=',end-p);
            if(*p=='['){
                if(input||end-p!=7||memcmp(p,"[input]",7))return 0;
                input=1;p=end;continue;
            }
            if(!eq)return 0;
            if(input){p=end;continue;}
            for(int k=0;k<4;k++)if((size_t)(eq-p)==strlen(inikeys[k])&&!memcmp(p,inikeys[k],eq-p))
                if(!mark(1,k,eq+1,end))return 0;
            p=end;
        }
        return 1;
    }
    char *p=ws(raw);
    if(*p!='{')return 0;
    p=ws(p+1);
    int seen=0;
    for(;;){
        char *end=quote(p);if(!end)return 0;
        int group=!strncmp(p,"\"runSettings\"",13)?1:!strncmp(p,"\"displaySettings\"",17)?2:0;
        if(!group||(seen&group))return 0;
        seen|=group;
        p=ws(end);if(*p!=':')return 0;
        p=ws(p+1);if(*p!='{')return 0;
        p=ws(p+1);
        while(*p!='}'){
            char *key=p;
            end=quote(p);if(!end)return 0;
            p=ws(end);if(*p!=':')return 0;
            p=ws(p+1);
            char *a=p,*b;
            int str=*p=='"';
            if(str){p=quote(p);if(!p)return 0;a++;b=p-1;}
            else{
                p+=strcspn(p,",} \t\r\n");
                b=p;
                if(a==b)return 0;
                if(!((b-a==4&&!memcmp(a,"true",4))||(b-a==5&&!memcmp(a,"false",5)))){
                    char *tail;strtol(a,&tail,10);
                    if(tail!=b||*a=='+')return 0;
                }
            }
            for(int k=0;k<4;k++)if((size_t)(end-key-2)==strlen(jsonkeys[k])&&!memcmp(key+1,jsonkeys[k],end-key-2)){
                if(group!=(k==2?1:2)||str==(k==2)||!mark(0,k,a,b))return 0;
            }
            p=ws(p);if(*p=='}')break;
            if(*p!=',')return 0;
            p=ws(p+1);if(*p=='}')return 0;
        }
        p=ws(p+1);if(*p=='}')return seen==3&&!*ws(p+1);
        if(*p!=',')return 0;
        p=ws(p+1);
    }
}
static int change(int ini,int k,int v){
    Field f=field[k];
    if(f.value<0||v<0||v>=count(ini,k))return 0;
    memcpy(edited,raw,f.start);
    strcpy(edited+f.start,choice(ini,k,v));
    strcat(edited,raw+f.start+f.len);
    return 1;
}
