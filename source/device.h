#pragma once
#include "pico.h"
#include <strings.h>
#define TM_DIR "sd:/_nds/TWiLightMenu/emulators/"
#define SD_ON TM_DIR "GBARunner3.nds"
#define SD_OFF SD_ON ".hub-off"
#define SD_TWO "sd:/_nds/GBARunner2_arm7dldi_dsi.nds"

static int origin(const char *arg,int fat,int sd){
    if(arg&&!strncasecmp(arg,"sd:/",4))return sd?1:-1;
    if(arg&&!strncasecmp(arg,"fat:/",5))return fat?0:-1;
    return fat==sd?-1:sd;
}
static int sd_active(void){
    if(missing(SD_ON))return executable(SD_TWO)?1:-1;
    return executable(SD_ON)?0:-1;
}
static int bios_ready(void){
    struct stat st;
    return !stat("sd:/_gba/bios.bin",&st)&&st.st_size==16384;
}
static int switch_sd(int old,int next){
    if(old<0||old>1||next!=1-old||sd_active()!=old)return 0;
    const char *src=old?SD_OFF:SD_ON,*dst=old?SD_ON:SD_OFF;
    if(!missing(dst)||!executable(src)||(!next&&!bios_ready())||
       (next&&!executable(SD_TWO)))return 0;
    if(rename(src,dst))return 0;
    if(missing(src)&&executable(dst)&&sd_active()==next)return 1;
    if(missing(src)&&executable(dst))rename(dst,src);
    return 0;
}
