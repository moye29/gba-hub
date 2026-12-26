#include <assert.h>
#include "../source/storage.h"
#include "../source/pico.h"
static void pico_test(void){
    const char *j="{\"fileAssociations\":{\"nes\":{\"appPath\":\"unrelated\"},\"gba\":{\"appPath\":\"/_gba/GBARunner3.nds\"}},\"dark\":false,\"name\":\"测试\\\".gba\"}";
    assert(!mkdir("fat:",0700)&&!mkdir("fat:/_pico",0700)&&!mkdir("fat:/_nds",0700)&&!mkdir("fat:/_gba",0700));
    assert(savefile(PICO_CFG,j,strlen(j))&&read_route()==0);
    assert(!set_route(1));
    unsigned char bin[1024]={0};
    bin[33]=2;bin[44]=128;bin[49]=3;bin[60]=128;
    for(int i=0;i<3;i++){
        char file[96];sprintf(file,"fat:%s",routes[i]);
        assert(savefile(file,bin,sizeof bin)&&present(i));
    }
    assert(set_route(1)&&read_route()==1&&set_route(2)&&set_route(0));
    assert(same(PICO_CFG,j,strlen(j))&&same(PICO_CFG ".hub-bak",j,strlen(j)));
    assert(savefile(PICO_CFG,"{}",2)&&!set_route(1)&&same(PICO_CFG,"{}",2));
    strcpy(launcher,"{\"fileAssociations\":{\"gba\":{\"appPath\":\"fat:/_gba/GBARunner3.nds\"}}}");
    assert(route()==0);
    strcpy(launcher,"{\"fileAssociations\":{\"gba\":{\"appPath\":\"/a\",\"appPath\":\"/_gba/GBARunner3.nds\"}}}");
    assert(route()<0);
    strcpy(launcher,"{\"fileAssociations\":{\"gba\":{\"appPath\":\"/custom.nds\"}}}");
    assert(route()<0);
    puts("Pico: missing, 3->2 ARM9->2 ARM7->3, backup, stale edits, unknown and duplicate checks passed");
}
#include "../source/frames.h"
#include "../source/skins.h"
static void test_skins(void){
    discover("fat:/");
    assert(total==FRAME_COUNT && visible==total);
    for(int i=0;i<total;i++)assert(set_hidden(i));
    discover("fat:/");
    assert(!visible&&step_skin(0,1)==-1&&picture(-1)==NULL);
    assert(set_hidden(0)&&position(0)==1&&step_skin(0,-1)==0);
    const char *f="fat:/_gba/skins/Retro.BMP";
    assert(savefile(f,frames[1],sizeof frames[1]));
    assert(savefile("fat:/_gba/skins/Wrong.bmp","bad",3));
    discover("fat:/");
    int k=FRAME_COUNT;
    assert(visible==3&&total==k+2&&step_skin(0,1)==k);
    assert(!strcmp(skins[k].title,"Retro")&&!memcmp(picture(k),frames[1],50230));
    assert(!delete_custom(0)&&!delete_custom(total)&&!set_hidden(k));
    assert(!picture(k+1)&&delete_custom(k)&&missing(f));
    assert(total==k+1&&visible==2&&missing("fat:/_gba/skins/trash"));
    assert(!strcmp(skins[k].title,"Wrong")&&delete_custom(k));
    assert(!mkdir("fat:/_gba/skins/trash",0700));
    const char *legacy="fat:/_gba/skins/trash/Retro.BMP";
    assert(savefile(legacy,"old",3));
    discover("fat:/");
    assert(total==FRAME_COUNT&&visible==1&&same(legacy,"old",3));
    discover("sd:/");
    assert(visible==FRAME_COUNT&&total==FRAME_COUNT);
    puts("Skin import, invalid BMP, hide, restore, direct deletion, legacy isolation and card isolation passed");
}
#include "../source/device.h"
static void device_test(void){
    assert(origin("sd:/GBAHub.nds",1,1)==1&&origin("fat:/GBAHub.nds",1,1)==0);
    assert(origin(NULL,1,1)<0&&origin("sd:/test",1,0)<0&&origin(NULL,0,1)==1);
    assert(!mkdir("sd:",0700)&&!mkdir("sd:/_nds",0700)&&!mkdir("sd:/_gba",0700));
    assert(!mkdir("sd:/_nds/TWiLightMenu",0700)&&!mkdir(TM_DIR,0700));
    unsigned char bin[16384]={0};
    bin[33]=2;bin[44]=128;bin[49]=3;bin[60]=128;
    assert(sd_active()<0&&savefile(SD_TWO,bin,1024));
    assert(sd_active()==1&&!switch_sd(1,0));
    assert(savefile(SD_OFF,bin,2048)&&!switch_sd(1,0));
    assert(savefile("sd:/_gba/bios.bin",bin,sizeof bin));
    assert(switch_sd(1,0)&&sd_active()==0&&!switch_sd(1,0));
    assert(switch_sd(0,1)&&sd_active()==1&&same(SD_TWO,bin,1024));
    assert(savefile(SD_ON,bin,2048)&&!switch_sd(0,1)&&same(SD_OFF,bin,2048));
    assert(same(PICO_CFG,"{}",2));
    strcpy(raw,"[emulation]\r\nframe=false\r\n[input]\r\nbuttonA=0\r\n");
    assert(parse(1)&&change(1,3,1)&&!strcmp(edited,"[emulation]\r\nframe=true\r\n[input]\r\nbuttonA=0\r\n"));
    strcat(raw,"[emulation]\nframe=true\n");assert(!parse(1));
    puts("Device routing, SD switch, collision, isolation and input preservation passed");
}
int main(void){
    pico_test();test_skins();device_test();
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

