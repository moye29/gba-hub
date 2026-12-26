#include <string.h>
#include <stdio.h>
#include "../source/ui.h"
static void pick(int i){
    current=frames[i];current_title=names[i];slot=i+1;slots=FRAME_COUNT;
}
int main(void){
    int values[]={0,0,1,0},found[]={1,1,1};
    FILE *f=fopen("screens.raw","wb");
    pick(5);preview(5,0);settings(6,0,0,5,1,values,0,0,"上下选项，左右调整");
    fwrite(screen,1,sizeof screen,f);fwrite(panel,1,sizeof panel,f);
    preview(0,1);picopage(0,1,0,"按 A 应用",found);
    pick(5);preview(5,0);library_page(0,0,6,11,0,"左右浏览全部边框",0);
    fwrite(screen,1,sizeof screen,f);fwrite(panel,1,sizeof panel,f);
    for(int i=0;i<7;i++)for(int n=0;n<FRAME_COUNT;n++)for(int v=0;v<2;v++){
        pick(n);preview(n,0);settings(i,v,v,n,v,values,1,v,"确认替换边框图片？");
    }
    if(fclose(f))return 1;
    f=fopen("borders.raw","wb");if(!f)return 1;
    for(int n=0;n<FRAME_COUNT;n++){
        pick(n);preview(n,0);
        settings(6,0,0,n,1,values,0,0,"上下选项，左右调整");
        if(fwrite(screen,sizeof screen,1,f)!=1)return 1;
    }
    return fclose(f);
}
