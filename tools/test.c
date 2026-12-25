#include <assert.h>
#include "../source/storage.h"
int main(void){
    const char *j="{\"runSettings\":{\"enableJit\":true,\"skipBiosIntro\":false},\"displaySettings\":{\"gbaScreen\":\"top\",\"gbaColorCorrection\":\"Oxy001\",\"maskWidth\":240,\"borderImage\":\"default\"}}";
    const char *i="[emulation]\r\nuseBottomScreen=false\r\nframe=false\r\ngbaColors=true\r\nskipIntro=true\r\n";
    for(int t=0;t<2;t++){
        const char *orig=t?i:j;
        for(int k=0;k<4;k++)for(int v=0;v<count(t,k);v++){
            strcpy(raw,orig);assert(parse(t));int old=field[k].value;
            assert(change(t,k,v));strcpy(raw,edited);
            assert(parse(t)&&field[k].value==v);
            assert(change(t,k,old)&&!strcmp(edited,orig));
        }
    }
    strcpy(raw,"{\"runSettings\":{},\"displaySettings\":{\"gbaScreen\":\"top\",\"gbaScreen\":\"top\"}}");
    assert(!parse(0));
    strcpy(raw,"[emulation]\nframe=unknown\n");assert(parse(1)&&!change(1,3,1));
    assert(savefile("cfg",j,strlen(j)));
    assert(readconfig("cfg",0)&&change(0,0,1));
    assert(savefile("cfg",edited,strlen(edited)));
    assert(same("cfg.hub-bak",j,strlen(j)));
    assert(savefile("cfg",i,strlen(i)));
    assert(same("cfg.hub-bak",j,strlen(j)));
    assert(savefile("cfg.hub-new","x",1));
    assert(!savefile("cfg",j,strlen(j))&&same("cfg",i,strlen(i)));
    puts("Config round trips, original backup and interrupted write checks passed");
}
