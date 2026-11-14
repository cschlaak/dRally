#ifndef __DOS_H
#define __DOS_H

// What is left of the DOS interface:
// the time of day, multiplayer_net_init.c's session timestamp.

#pragma pack(push, 1)
struct dostime_t {
    unsigned char   hour;       /* 0-23 */
    unsigned char   minute;     /* 0-59 */
    unsigned char   second;     /* 0-59 */
    unsigned char   hsecond;    /* 1/100 second; 0-99 */
};
#pragma pack(pop)

void _dos_gettime(struct dostime_t * __time);

#endif // __DOS_H
