#ifndef QUEUE_H
#define QUEUE_H

#include "domain/packet.h"

typedef struct QueueNode {
    Packet packet;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

Queue createQueue(void);
int   isEmptyQueue(const Queue *q);
int   enqueue(Queue *q, Packet p);          /* 1 = success, 0 = allocation failure */
int   dequeue(Queue *q, Packet *out);       /* 1 = success, 0 = queue empty        */
int   frontQueue(const Queue *q, Packet *out); /* peek, does not remove            */
void  destroyQueue(Queue *q);

#endif
