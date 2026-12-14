#include <stdio.h>
#include "presentation/display.h"

void displayPacket(const Packet *p) {
    printf("[P%d | %s | \"%s\"]", p->id,
           p->priority == PRIORITY_URGENT ? "Urgent" : "Normal", p->data);
}

void displayStack(const Stack *s) {
    printf("Urgent packets (Top -> Bottom), %d total:\n", s->size);
    if (isEmptyStack(s)) { printf("  (empty)\n"); return; }
    for (const StackNode *n = s->top; n; n = n->next) {
        printf("  %s ", n == s->top ? "TOP>" : "    ");
        displayPacket(&n->packet);
        printf("\n");
    }
}

void displayQueue(const Queue *q) {
    printf("Normal packets (Front -> Rear), %d total:\n", q->size);
    if (isEmptyQueue(q)) { printf("  (empty)\n"); return; }
    for (const QueueNode *n = q->front; n; n = n->next) {
        printf("  %s ", n == q->front ? "FRONT>" : "      ");
        displayPacket(&n->packet);
        printf("\n");
    }
}

void displayRouterState(const Router *r) {
    printf("\n----- Router State -----\n");
    displayStack(&r->urgent);
    printf("\n");
    displayQueue(&r->normal);
    printf("------------------------\n");
}
