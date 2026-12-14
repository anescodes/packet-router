#ifndef PACKET_H
#define PACKET_H

#define PACKET_DATA_SIZE 64
#define PRIORITY_NORMAL  0
#define PRIORITY_URGENT  1

typedef struct {
    int  id;                        /* unique packet identifier */
    int  priority;                  /* 0 = Normal, 1 = Urgent   */
    char data[PACKET_DATA_SIZE];    /* symbolic packet data     */
} Packet;

#endif
