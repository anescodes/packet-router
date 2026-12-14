#ifndef ROUTER_SERVICE_H
#define ROUTER_SERVICE_H

#include "domain/packet.h"
#include "data_structures/stack.h"
#include "data_structures/queue.h"

typedef struct {
    Stack urgent;   /* priority 1 -> LIFO */
    Queue normal;   /* priority 0 -> FIFO */
    int   nextId;   /* auto-incremented unique id */
} Router;

Router initRouter(void);
/* Creates a packet with a unique id and stores it. Returns 1 on success. */
int  receivePacket(Router *r, int priority, const char *data, Packet *created);
/* Urgent stack first, then normal queue. Returns 0 if nothing to transmit. */
int  transmitPacket(Router *r, Packet *out);
void destroyRouter(Router *r);

#endif
