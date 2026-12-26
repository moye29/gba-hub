#define THIRD "sd:/_nds/TWiLightMenu/emulators/GBARunner3.nds"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef HOST
#define DATA "work/gallery/"
#define ROOT "outputs/DSi-SD-original/roms/gba/"
#else
#include <nds.h>
#include <fat.h>
#include <dirent.h>
#include <unistd.h>
#define DATA "sd:/_gba/hall/"
#define ROOT "sd:/roms/gba/"
#endif
#define MAX_GAMES 512
#define ROWS 6
typedef uint16_t Pixel;
typedef struct {char file[256],title[256];int art;bool saved;} Game;
static Game games[MAX_GAMES];
static int ids[MAX_GAMES],count,total,pos;
static bool saves;
static unsigned char font[65536][28];
static Pixel top[192][256],bottom[192][256],cover[115][128];
static Pixel (*screen)[256];
static FILE *art;
static bool exists(const char *p){struct stat s;return !stat(p,&s);}
static int compare(const void *l,const void *r){return strcmp(((Game*)l)->file,((Game*)r)->file);}
static bool init(void){
 FILE *fp=fopen(DATA "font.bin","rb");
 if(!fp||fread(font,1,sizeof font,fp)!=sizeof font)return false;
 fclose(fp);
 art=fopen(DATA "art.bin","rb");
 fp=fopen(DATA "catalog.tsv","rb"); if(!fp||!art)return false;
 char line[640],path[320];
 while(fgets(line,sizeof line,fp)&&total<MAX_GAMES){
  char *name=strtok(line,"\t"),*title=strtok(NULL,"\t"),*index=strtok(NULL,"\r\n");
  if(!name||!title||!index||strlen(name)>250||strlen(title)>250||strpbrk(name,"/:\\")!=NULL)continue;
  snprintf(path,sizeof path,ROOT "%s",name); if(!exists(path))continue;
  Game *g=&games[total++]; strcpy(g->file,name);strcpy(g->title,title);g->art=atoi(index);
 }
 fclose(fp);
#ifndef HOST
 DIR *dir=opendir(ROOT); if(!dir)return false;
 struct dirent *entry;
 while((entry=readdir(dir))&&total<MAX_GAMES){
  char *name=entry->d_name;
  int n=strlen(name);
  if(n<5||n>250||strcasecmp(name+n-4,".gba"))continue;
  int i=0;while(i<total&&strcasecmp(name,games[i].file))i++;
  if(i<total)continue;
  Game *g=&games[total++];strcpy(g->file,name);strcpy(g->title,name);
  g->title[n-4]=0;g->art=-1;
 }
 closedir(dir);
#endif
 qsort(games,total,sizeof(Game),compare);
 for(int i=0;i<total;i++){
  snprintf(path,sizeof path,ROOT "%s",games[i].file);
  strcpy(path+strlen(path)-3,"sav");
  games[i].saved=exists(path);
 }
 return true;
}
static void filter(bool only){
 count=0;pos=0;saves=only;
 for(int i=0;i<total;i++)if(!only||games[i].saved)ids[count++]=i;
 if(!count&&only)filter(false);
}
static void move(int delta){
 pos=(pos+delta+count)%count;
}
static void page(int step){
 int pages=(count+ROWS-1)/ROWS;
 pos=((pos/ROWS+step+pages)%pages)*ROWS+pos%ROWS;
 if(pos>=count)pos=count-1;
}
static Pixel color(int rgb){
 return 0x8000|((rgb>>19)&31)|((rgb>>6)&992)|((rgb<<7)&31744);
}
static void box(int x,int y,int w,int h,int rgb){
 Pixel p=color(rgb);
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)screen[j][i]=p;
}
static void pill(int x,int y,int w,int h,int rgb){
 box(x+3,y,w-6,h,rgb);box(x+1,y+1,w-2,h-2,rgb);box(x,y+3,w,h-6,rgb);
}
static int next(const char **s){
 const unsigned char *p=(const unsigned char *)*s;
 unsigned c=*p++;int n=c<128?0:c<224?1:c<240?2:3;
 if(n)c&=0x7f>>(n+1);
 while(n-- && (*p&192)==128)c=(c<<6)|(*p++&63);
 *s=(const char *)p;
 return c<65536&&font[c][0]?c:'?';
}
static const char *label(int x,int y,const char *s,int rgb,int limit){
 Pixel p=color(rgb);
 while(*s){
  const char *old=s;
  unsigned char *g=font[next(&s)];
  if(x+g[0]>limit)return old;
  for(int j=0;j<13;j++)for(int i=0;i<g[0]&&i<16;i++)
   if(g[1+j*2+i/8]&(128>>(i%8)))screen[y+j][x+i]=p;
  x+=g[0];
 }
 return s;
}
#define WHITE 0xffffff
#define INK 0x183650
#define BLUE 0x006ea8
#define MUTED 0x486881
#define TEAL 0x008471
static void draw(int status){
 if(count==0){
  screen=top;
  box(0,0,256,192,0xeaf3fa);
  box(0,0,256,24,INK);
  box(0,24,256,2,0x28c7d7);
  label(10,5,"GAME BOY ADVANCE",WHITE,250);
  pill(12,55,232,84,WHITE);
  label(27,72,"暂无游戏",INK,245);
  label(27,100,"0 / 512",MUTED,245);
  screen=bottom;
  box(0,0,256,192,0xeaf2f8);
  box(0,0,256,25,WHITE);
  label(10,6,"全部游戏",INK,230);
  label(16,54,"请将 .gba 文件放入",INK,246);
  pill(14,80,228,34,BLUE);
  label(26,90,"sd:/roms/gba/",WHITE,247);
  box(0,167,256,25,INK);
  label(155,173,"B 返回主页",WHITE,254);
  return;
 }
 char txt[64];
 Game *g=&games[ids[pos]];
 screen=top;box(0,0,256,192,0xeaf3fa);
 for(int j=32;j<192;j+=8)box(0,j,256,1,0xe4eff8);
 box(0,0,256,24,INK);box(0,24,256,2,0x28c7d7);
 label(10,5,"GAME BOY ADVANCE",WHITE,180);
 snprintf(txt,sizeof txt,"%03d / %03d",pos+1,count);label(188,5,txt,0xa1ecff,255);
 pill(8,41,136,123,0xb4cedf);pill(8,39,136,123,WHITE);
 if(g->art>=0&&!fseek(art,g->art*sizeof cover,SEEK_SET)&&fread(cover,1,sizeof cover,art)==sizeof cover){
  for(int i=0;i<115;i++)memcpy(&top[43+i][12],cover[i],256);
 }else{
  pill(12,43,128,115,0x235c90);box(12,51,128,2,0x79cfee);box(12,149,128,2,0x79cfee);label(20,61,"GAME BOY ADVANCE",0xa1ecff,136);char tag[80];snprintf(tag,sizeof tag,"%.70s",g->title);char *sub=strchr(tag,32);if(sub)*sub++=0;label(20,90,tag,WHITE,135);if(sub)label(20,109,sub,WHITE,135);
 }
 label(153,42,exists(THIRD)?"GBARunner3":"GBARunner2",BLUE,255);
 char title[256];strcpy(title,g->title);char *part=strchr(title,32);if(part && strlen(title)>22){*part++=0;label(153,65,title,INK,251);}else part=NULL;const char *line=part?part:title;
 for(int i=part?1:0;i<4&&*line;i++){line=label(153,65+16*i,line,INK,251);while(*line==' ')line++;}
 pill(153,139,85,19,g->saved?TEAL:0xd2e3ef);
 label(161,142,g->saved?"已有存档":"暂无存档",g->saved?WHITE:MUTED,250);
 label(9,172,g->file,MUTED,249);
 screen=bottom;box(0,0,256,192,0xeaf2f8);
 box(0,0,256,25,WHITE);label(89,6,"Y Hub",BLUE,147);label(10,6,saves?"我的存档":"全部游戏",INK,113);
 snprintf(txt,sizeof txt,"L   %02d / %02d   R",1+pos/ROWS,(count+ROWS-1)/ROWS);
 label(154,6,txt,BLUE,254);
 int first=pos-pos%ROWS;
 for(int r=0;r<ROWS&&first+r<count;r++){
  Game *row=&games[ids[first+r]];
  int y=27+23*r;bool on=first+r==pos;
  pill(5,y,246,22,on?BLUE:WHITE);
  snprintf(txt,sizeof txt,"%02d",ids[first+r]+1);
  label(12,y+4,txt,on?0xaff4ff:MUTED,38);
  label(39,y+4,row->title,on?WHITE:INK,233);
  if(row->saved)pill(236,y+8,6,6,on?0x92ffe2:TEAL);
 }
 box(0,167,256,25,INK);
 if(status)label(11,173,status==1?"正在启动游戏…":"启动失败，请检查文件或存档路径",WHITE,253);
 else{
  label(9,173,"A 启动",WHITE,70);label(79,173,saves?"X 全部":"X 存档",WHITE,146);
  label(155,173,"B 返回主页",WHITE,254);
 }
}
#define HUB "sd:/GBAHub.nds"
#define RUNNER "sd:/_nds/GBARunner2_arm7dldi_dsi.nds"
#ifdef HOST
#define INI "work/test-bootstrap.ini"
#else
#define INI "sd:/_nds/nds-bootstrap.ini"
#endif
static bool configure(const char *rom){
 static char data[16384],line[768];
 const char *keys[]={"NDS_PATH","HOMEBREW_ARG","BOOST_CPU","BOOST_VRAM","DSI_MODE","RAM_DRIVE_PATH"};
 const char *values[]={RUNNER,rom,"1","0","0",""};
 FILE *fp=fopen(INI,"rb");
 if(!fp)return false;
 size_t used=0;unsigned flags=0;
 while(fgets(line,sizeof line,fp)){
  for(int i=0;i<6;i++){
   size_t n=strlen(keys[i]);
   if(!strncmp(line,keys[i],n)&&line[n+strspn(line+n," \t")]=='='){
    snprintf(line,sizeof line,"%s = %s\n",keys[i],values[i]);flags|=1<<i;break;
   }
  }
  size_t n=strlen(line);
  if(used+n>=sizeof data){fclose(fp);return false;}
  memcpy(data+used,line,n);used+=n;
 }
 long oldSize=ftell(fp);bool ok=feof(fp)&&flags==63&&oldSize>0&&oldSize<sizeof data;
 fclose(fp);if(!ok)return false;
 fp=fopen(INI,"r+b");if(!fp)return false;
 ok=fwrite(data,1,used,fp)==used;
 if(ok)ok=fflush(fp)==0&&ftruncate(fileno(fp),used)==0;
 return fclose(fp)==0&&ok;
}
#ifdef HOST
int main(void){
 if(!init())return 1;
 filter(false);
 for(int i=0;i<count;i++){
  char path[320];
  snprintf(path,sizeof path,"sd:/roms/gba/%s",games[ids[pos]].file);
  if(!configure(path))return 4;
  draw(0);
  if(i==0||i==13||i==64){
   char fn[60];sprintf(fn,"work/preview%d.raw",i);FILE *f=fopen(fn,"wb");fwrite(top,sizeof top,1,f);fwrite(bottom,sizeof bottom,1,f);fclose(f);
  }
  move(1);
 }
 if(count!=65||pos!=0)return 2;printf("games %d wrap %d ",count,pos);
 page(-1);printf("last page %d ",pos);page(1);
 filter(true);printf("saves %d\n",count);draw(0);
 return count!=4;
}
#endif

#ifndef HOST
#define BOOT "sd:/_nds/nds-bootstrap-hb-release.nds"
static int upper,lower;
static void show(int status){
 draw(status);
 swiWaitForVBlank();
 memcpy(bgGetGfxPtr(upper),top,sizeof top);
 memcpy(bgGetGfxPtr(lower),bottom,sizeof bottom);
}
// SD-only handoff based on Chishm and WinterMute's nds_loader_arm9 (GPL v2+).
// The matching ARM7 loader is from NTR_Forwarder SD-30.
extern const uint32_t loader[];
static void boot(uint32_t cluster,const char *app,const char *rom){
 unsigned char arg[384]={0};
 size_t len=strlen(app)+1,extra=rom?strlen(rom)+1:0;
 if(len+extra>=sizeof arg)return;
 memcpy(arg,app,len);
 if(rom)memcpy(arg+len,rom,extra);
 len+=extra;
 irqDisable(IRQ_ALL);
 vramSetBankC(VRAM_C_LCD);
 volatile uint32_t *p=(volatile uint32_t*)0x06840000;
 for(int i=0;i<0x6488/4;i++)p[i]=(i<0x6210/4)?loader[i]:0;
 p[1]=cluster;p[2]=1;p[3]=1;p[4]=0x6488;p[5]=len;p[7]=1;p[8]=1;

 volatile uint16_t *args=(volatile uint16_t*)0x06846488;
 for(int i=0;i<len;i+=2)args[i/2]=arg[i]|(arg[i+1]<<8);
 vramSetBankC(VRAM_C_ARM7_0x06000000);
 REG_EXMEMCNT |= ARM7_OWNS_ROM | ARM7_OWNS_CARD;
 *(volatile uint32_t*)0x02fffffc=0;
 *(volatile uint32_t*)0x02fffe04=0xe59ff018;
 *(volatile uint32_t*)0x02fffe24=0x02fffe04;
 DC_FlushAll();
 resetARM7(0x06000000);
 swiSoftReset();
}
static void launch(void){
 char path[320],save[320],shortName[16]={0};
 Game *g=&games[ids[pos]];
 snprintf(path,sizeof path,ROOT "%s",g->file);
 struct stat st;
 bool direct=exists(THIRD);
 const char *app=direct?THIRD:BOOT;
 if(!isDSiMode()||stat(app,&st)||st.st_ino<2||st.st_size<512||(!direct&&!exists(RUNNER))||!exists(path))return;
 if(direct&&!exists("sd:/_gba/bios.bin"))return;
 bool ascii=true;
 for(const char *s=g->file;*s;s++)if((unsigned char)*s>=128)ascii=false;
 if(!ascii){
  if(!FAT_getShortNameFor(path,shortName)||!shortName[0])return;
  snprintf(path,sizeof path,ROOT "%s",shortName);
  strcpy(save,path);strcpy(save+strlen(save)-3,"sav");
  if(!g->saved && exists(save))return;
  if(g->saved){
   char original[320];struct stat a,b;
   snprintf(original,sizeof original,ROOT "%s",g->file);
   strcpy(original+strlen(original)-3,"sav");
   if(stat(original,&a)||stat(save,&b)||a.st_ino!=b.st_ino)return;
  }
 }
 if(strlen(path)>240||!exists(path)||(!direct&&!configure(path)))return;
 FILE *f=fopen(DATA "last.txt","wb");
 if(f){fputs(g->file,f);fclose(f);}
 fclose(art);
 boot(st.st_ino,app,direct?path:NULL);
}
int main(int argc,char **argv){
 if(!fatInitDefault()||!init()){
  consoleDemoInit();printf("GBA Library\nCheck sd:/_gba/hall/\nAnd sd:/roms/gba/");
  for(;;)swiWaitForVBlank();
 }
 filter(false);
 FILE *last=fopen(DATA "last.txt","rb");
 if(last){
  char name[256];if(fgets(name,sizeof name,last))for(int i=0;i<count;i++)if(!strcmp(games[i].file,name))pos=i;
  fclose(last);
 }
 if(argc==2&&argv&&argv[1]){
  int list,index;
  if(sscanf(argv[1],"hub-return:%d:%d",&list,&index)==2&&
     (list==0||list==1)&&index>=0&&index<MAX_GAMES){
   filter(list!=0);
   if(index<count)pos=index;
  }
 }
 lcdMainOnTop();
 videoSetMode(MODE_5_2D);videoSetModeSub(MODE_5_2D);
 vramSetBankA(VRAM_A_MAIN_BG);vramSetBankC(VRAM_C_SUB_BG);
 upper=bgInit(3,BgType_Bmp16,BgSize_B16_256x256,0,0);
 lower=bgInitSub(3,BgType_Bmp16,BgSize_B16_256x256,0,0);
 keysSetRepeat(19,6);
 scanKeys();show(0);
 while(keysHeld()&(KEY_B|KEY_Y|KEY_TOUCH)){swiWaitForVBlank();scanKeys();}
 for(;;){
  swiWaitForVBlank();scanKeys();
  unsigned k=keysDown(),repeat=keysDownRepeat()|k;
  bool tapHub=false;
  if(k&KEY_TOUCH){touchPosition t;touchRead(&t);tapHub=t.py<25&&t.px>=84&&t.px<146;}
  if((k&KEY_Y)||tapHub){
   struct stat hub;
   if(isDSiMode()&&!stat(HUB,&hub)&&hub.st_size>=512&&hub.st_ino>=2){
    char source[40];
    snprintf(source,sizeof source,"gba-hall-v1:%d:%d",saves?1:0,pos);
    fclose(art);
    boot(hub.st_ino,HUB,source);
   }
   show(2);continue;
  }
  if(!count){if(k&KEY_B)systemReboot();continue;}
  int tap=-1;
  if(k&KEY_TOUCH){
   touchPosition p;touchRead(&p);
   if(p.py>=27&&p.py<165)tap=(pos/ROWS)*ROWS+(p.py-27)/23;
   if(p.py>=167)k|=p.px<68?KEY_A:p.px<146?KEY_X:KEY_B;
   if(p.py<25){
    k|=p.px<84?KEY_X:p.px<204?KEY_L:KEY_R;
   }
  }
  if(k&KEY_B){if(saves)filter(false);else {systemReboot(); for(;;)swiWaitForVBlank();}}
  else if(k&KEY_X)filter(!saves);
  else if((k&KEY_A)||tap==pos){show(1);launch();show(2);continue;}
  else if(tap>=0&&tap<count)pos=tap;
  else if(repeat&KEY_UP)move(-1);
  else if(repeat&KEY_DOWN)move(1);
  else if(repeat&(KEY_LEFT|KEY_L))page(-1);
  else if(repeat&(KEY_RIGHT|KEY_R))page(1);
  else continue;
  show(0);
 }
}
#endif


