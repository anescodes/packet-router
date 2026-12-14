#include <string.h>
#include "services/router_service.h"

Router initRouter(void) {
    Router r;
    r.urgent = createStack();
    r.normal = createQueue();
    r.nextId = 1;
    return r;
}

int receivePacket(Router *r, int priority, const char *data, Packet *created) {
    Packet p;
    p.id = r->nextId;
    p.priority = (priority == PRIORITY_URGENT) ? PRIORITY_URGENT : PRIORITY_NORMAL;
    strncpy(p.data, data ? data : "", PACKET_DATA_SIZE - 1);
    p.data[PACKET_DATA_SIZE - 1] = '\0';

    int ok = (p.priority == PRIORITY_URGENT) ? push(&r->urgent, p)
                                             : enqueue(&r->normal, p);
    if (!ok) return 0;
    r->nextId++;
    if (created) *created = p;
    return 1;
}

int transmitPacket(Router *r, Packet *out) {
    if (!isEmptyStack(&r->urgent)) return pop(&r->urgent, out);
    if (!isEmptyQueue(&r->normal)) return dequeue(&r->normal, out);
    return 0;
}

void destroyRouter(Router *r) {
    destroyStack(&r->urgent);
    destroyQueue(&r->normal);
}
