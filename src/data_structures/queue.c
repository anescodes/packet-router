#include <stdlib.h>
#include "data_structures/queue.h"

Queue createQueue(void) {
    Queue q;
    q.front = NULL;
    q.rear = NULL;
    q.size = 0;
    return q;
}

int isEmptyQueue(const Queue *q) {
    return q == NULL || q->front == NULL;
}

int enqueue(Queue *q, Packet p) {
    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) return 0;
    node->packet = p;
    node->next = NULL;
    if (q->rear) q->rear->next = node;
    else         q->front = node;
    q->rear = node;
    q->size++;
    return 1;
}

int dequeue(Queue *q, Packet *out) {
    if (isEmptyQueue(q)) return 0;
    QueueNode *node = q->front;
    if (out) *out = node->packet;
    q->front = node->next;
    if (!q->front) q->rear = NULL;
    free(node);
    q->size--;
    return 1;
}

int frontQueue(const Queue *q, Packet *out) {
    if (isEmptyQueue(q)) return 0;
    if (out) *out = q->front->packet;
    return 1;
}

void destroyQueue(Queue *q) {
    while (!isEmptyQueue(q)) dequeue(q, NULL);
}
