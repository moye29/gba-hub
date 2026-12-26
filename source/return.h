#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#define HALL_APP "sd:/_gba/hall/hall.nds"
#define LOADER_BYTES 0x6210
static int hall_request(int vol,int argc,char **argv,char out[40]){
    if(vol!=1||argc!=2||!argv||!argv[0]||!argv[1]||
       strcasecmp(argv[0],"sd:/GBAHub.nds"))return 0;
    const char *s=argv[1];
    if(strncmp(s,"gba-hall-v1:",12))return 0;
    s+=12;
    if((s[0]!='0'&&s[0]!='1')||s[1]!=':'||!s[2])return 0;
    unsigned index=0;
    for(int i=2;s[i];i++){
        if(i>=5||s[i]<'0'||s[i]>'9')return 0;
        index=index*10+s[i]-'0';
    }
    if(index>=512)return 0;
    snprintf(out,40,"hub-return:%c:%u",*s,index);
    return 1;
}

// Locate the paired Hall's SD-30 loader by its header and full checksum.
// The loader stays inside Hall. Hub never takes a boot path from the caller.
static int hall_loader(FILE *f,uint32_t *code){
    static const unsigned char hdr[]={7,0,0,234,255,255,255,15};
    unsigned char block[4096];
    for(long base=0x4000;base<0x80000;base+=sizeof block-4){
        if(fseek(f,base,SEEK_SET))return 0;
        size_t n=fread(block,1,sizeof block,f);
        if(n<sizeof hdr)return 0;
        for(size_t i=0;i+sizeof hdr<=n;i+=4){
            if(memcmp(block+i,hdr,sizeof hdr))continue;
            if(fseek(f,base+(long)i,SEEK_SET)||
               fread(code,1,LOADER_BYTES,f)!=LOADER_BYTES)return 0;
            uint32_t crc=0xffffffffu;
            for(unsigned j=0;j<LOADER_BYTES;j++){
                crc^=((unsigned char*)code)[j];
                for(int bit=0;bit<8;bit++)crc=(crc>>1)^((crc&1)?0xedb88320u:0);
            }
            if(~crc==3768142912u)return 1;
        }
        if(n<sizeof block)return 0;
    }
    return 0;
}
