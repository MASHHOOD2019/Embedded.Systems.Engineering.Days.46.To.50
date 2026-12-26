#include "frame.h"
#include <string.h>
uint16_t frame_crc16(const uint8_t *data, size_t len){
    uint16_t crc=0xFFFF;
    for(size_t i=0;i<len;i++){ crc^=(uint16_t)data[i]<<8;
        for(int b=0;b<8;b++) crc=(crc&0x8000)?(uint16_t)((crc<<1)^0x1021):(uint16_t)(crc<<1); }
    return crc;
}
frame_status frame_encode(uint8_t type,const uint8_t *payload,uint8_t len,
                          uint8_t *out,size_t out_cap,size_t *out_len){
    if(!out||!out_len||(len&&!payload)) return FRAME_ERR_ARG;
    if(len>FRAME_MAX_PAYLOAD) return FRAME_ERR_TOO_BIG;
    size_t total=2u+1u+1u+len+2u;
    if(out_cap<total) return FRAME_ERR_TOO_BIG;
    out[0]=0xAA; out[1]=0x55; out[2]=len; out[3]=type;
    if(len) memcpy(out+4,payload,len);
    uint16_t crc=frame_crc16(out+2,2u+len);
    out[4+len]=(uint8_t)(crc>>8); out[5+len]=(uint8_t)crc;
    *out_len=total; return FRAME_OK;
}
void frame_parser_init(frame_parser *p){ if(p) memset(p,0,sizeof *p); }
static void drop_first(frame_parser *p){ /* resync: keep any overlapping AA */
    size_t i=1; while(i<p->pos && p->buf[i]!=0xAA) i++;
    if(i<p->pos){ memmove(p->buf,p->buf+i,p->pos-i); p->pos-=i; } else p->pos=0;
    p->resyncs++;
}
int frame_parser_feed(frame_parser *p,uint8_t byte,uint8_t *type,
                      uint8_t *payload,uint8_t *payload_len){
    if(!p||!type||!payload||!payload_len) return 0;
    if(p->pos==0 && byte!=0xAA) return 0;            /* hunting for sync */
    if(p->pos==1 && byte!=0x55){ p->pos=(byte==0xAA)?1:0; if(p->pos) p->buf[0]=0xAA; p->resyncs++; return 0; }
    if(p->pos>=sizeof p->buf){ drop_first(p); }
    p->buf[p->pos++]=byte;
    if(p->pos==3 && p->buf[2]>FRAME_MAX_PAYLOAD){ p->oversize++; drop_first(p); return 0; }
    if(p->pos<4) return 0;
    size_t total=2u+1u+1u+p->buf[2]+2u;
    if(p->pos<total) return 0;
    uint16_t want=(uint16_t)((p->buf[total-2]<<8)|p->buf[total-1]);
    uint16_t got=frame_crc16(p->buf+2,2u+p->buf[2]);
    if(want!=got){ p->crc_errors++; drop_first(p); return 0; }
    *type=p->buf[3]; *payload_len=p->buf[2];
    if(p->buf[2]) memcpy(payload,p->buf+4,p->buf[2]);
    p->pos=0; p->frames_ok++; return 1;
}
