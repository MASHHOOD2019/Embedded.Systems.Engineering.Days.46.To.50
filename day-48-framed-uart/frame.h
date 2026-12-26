#ifndef FRAME_H
#define FRAME_H
#include <stddef.h>
#include <stdint.h>
/* Wire format: AA 55 | len(1) | type(1) | payload[len] | crc16 hi lo
   CRC-16/CCITT-FALSE over len..payload. Parser resynchronises after garbage,
   rejects oversize lengths without overflowing, and never writes past the
   caller buffer. Feed bytes one at a time (ISR-friendly, O(1) per byte). */
#define FRAME_MAX_PAYLOAD 64
typedef enum { FRAME_OK=0, FRAME_ERR_ARG=-1, FRAME_ERR_TOO_BIG=-2 } frame_status;
typedef struct {
    uint8_t buf[2+1+1+FRAME_MAX_PAYLOAD+2];
    size_t pos;          /* bytes collected for the current candidate */
    unsigned frames_ok, crc_errors, resyncs, oversize;
} frame_parser;
uint16_t frame_crc16(const uint8_t *data, size_t len);
frame_status frame_encode(uint8_t type, const uint8_t *payload, uint8_t len,
                          uint8_t *out, size_t out_cap, size_t *out_len);
void frame_parser_init(frame_parser *p);
/* Returns 1 when a complete valid frame is in type/payload/payload_len. */
int frame_parser_feed(frame_parser *p, uint8_t byte, uint8_t *type,
                      uint8_t *payload, uint8_t *payload_len);
#endif
