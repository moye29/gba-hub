#include <string.h>
#include <stdio.h>
static const char *names[]={"Pearl","Snow","Ivory","Silver","Ink"};
#include "../source/ui.h"
int main(void){
    int values[]={0,0,1,0},found[]={1,1,1};
    FILE *f=fopen("screens.raw","wb");
    preview(0,0);settings(2,0,0,0,1,values,0,0,"上下选项，左右调整");
    fwrite(screen,1,sizeof screen,f);fwrite(panel,1,sizeof panel,f);
    preview(0,1);picopage(0,1,0,"按两次 A 应用",found);
    fwrite(screen,1,sizeof screen,f);fwrite(panel,1,sizeof panel,f);
    for(int i=0;i<7;i++)for(int n=0;n<5;n++)for(int v=0;v<2;v++){
        preview(n,0);settings(i,v,v,n,v,values,1,v,"确认替换边框图片？");
    }
    return fclose(f);
}
