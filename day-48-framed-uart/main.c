#include "frame.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int feed_all(frame_parser *p,const uint8_t *d,size_t n,uint8_t *t,uint8_t *pl,uint8_t *ln){
    int got=0; for(size_t i=0;i<n;i++) got+=frame_parser_feed(p,d[i],t,pl,ln); return got;
}
int main(void){
    uint8_t out[80], type=0, payload[FRAME_MAX_PAYLOAD], len=0; size_t out_len=0;
    /* known CRC check value for "123456789" is 0x29B1 */
    assert(frame_crc16((const uint8_t*)"123456789",9)==0x29B1);
    assert(frame_encode(0x10,(const uint8_t*)"hello",5,out,sizeof out,&out_len)==FRAME_OK);
    frame_parser p; frame_parser_init(&p);
    assert(feed_all(&p,out,out_len,&type,payload,&len)==1);
    assert(type==0x10&&len==5&&memcmp(payload,"hello",5)==0);
    /* garbage + overlapping sync bytes before a valid frame still resync */
    const uint8_t junk[]={0x00,0xAA,0xAA,0x13,0x55};
    assert(feed_all(&p,junk,sizeof junk,&type,payload,&len)==0);
    assert(feed_all(&p,out,out_len,&type,payload,&len)==1);
    /* corrupted payload is rejected, next good frame still parses */
    uint8_t bad[80]; memcpy(bad,out,out_len); bad[5]^=0xFF;
    assert(feed_all(&p,bad,out_len,&type,payload,&len)==0);
    assert(p.crc_errors>=1);
    assert(feed_all(&p,out,out_len,&type,payload,&len)==1);
    /* oversize length byte is refused, no overflow, parser recovers */
    const uint8_t big[]={0xAA,0x55,0xFF,0x01,0x02};
    assert(feed_all(&p,big,sizeof big,&type,payload,&len)==0);
    assert(p.oversize>=1);
    assert(feed_all(&p,out,out_len,&type,payload,&len)==1);
    /* zero-length payload and encode argument validation */
    assert(frame_encode(0x01,NULL,0,out,sizeof out,&out_len)==FRAME_OK);
    assert(feed_all(&p,out,out_len,&type,payload,&len)==1&&len==0);
    assert(frame_encode(0x01,(const uint8_t*)"x",FRAME_MAX_PAYLOAD+1,out,sizeof out,&out_len)==FRAME_ERR_TOO_BIG);
    assert(frame_encode(0x01,NULL,3,out,sizeof out,&out_len)==FRAME_ERR_ARG);
    /* two frames back to back */
    uint8_t two[160]; size_t l1=0,l2=0;
    frame_encode(1,(const uint8_t*)"a",1,two,sizeof two,&l1);
    frame_encode(2,(const uint8_t*)"bc",2,two+l1,sizeof two-l1,&l2);
    assert(feed_all(&p,two,l1+l2,&type,payload,&len)==2&&type==2&&len==2);
    printf("framed-uart: all tests passed (crc=0x29B1, roundtrip, garbage resync, crc reject+recover, oversize refuse, empty payload, back-to-back, frames_ok=%u crc_errors=%u resyncs=%u)\n",
           p.frames_ok,p.crc_errors,p.resyncs);
    return 0;
}
