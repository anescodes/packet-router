#ifndef DISPLAY_H
#define DISPLAY_H

#include "domain/packet.h"
#include "services/router_service.h"

void displayPacket(const Packet *p);
void displayStack(const Stack *s);   /* Top -> Bottom */
void displayQueue(const Queue *q);   /* Front -> Rear */
void displayRouterState(const Router *r);

#endif
