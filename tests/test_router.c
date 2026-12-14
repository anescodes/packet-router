#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "services/router_service.h"

int main(void) {
    Router r = initRouter();
    Packet p;

    /* both empty -> nothing to transmit */
    assert(!transmitPacket(&r, &p));

    /* normal packet goes to the queue */
    assert(receivePacket(&r, 0, "N1", &p) && p.id == 1);
    assert(r.normal.size == 1 && r.urgent.size == 0);

    /* urgent packet goes to the stack */
    assert(receivePacket(&r, 1, "U1", &p) && p.id == 2);
    assert(r.urgent.size == 1);

    receivePacket(&r, 0, "N2", NULL);   /* id 3 */
    receivePacket(&r, 1, "U2", NULL);   /* id 4 */

    /* urgent first, most recent first (LIFO) */
    assert(transmitPacket(&r, &p) && strcmp(p.data, "U2") == 0);
    assert(transmitPacket(&r, &p) && strcmp(p.data, "U1") == 0);
    /* then normal in arrival order (FIFO) */
    assert(transmitPacket(&r, &p) && strcmp(p.data, "N1") == 0);
    assert(transmitPacket(&r, &p) && strcmp(p.data, "N2") == 0);
    assert(!transmitPacket(&r, &p));

    /* urgent arriving later still jumps ahead of waiting normals */
    receivePacket(&r, 0, "N3", NULL);
    receivePacket(&r, 1, "U3", NULL);
    assert(transmitPacket(&r, &p) && strcmp(p.data, "U3") == 0);

    destroyRouter(&r);
    assert(!transmitPacket(&r, &p));
    printf("test_router: all tests passed\n");
    return 0;
}
