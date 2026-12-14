#include <stdlib.h>
#include "data_structures/stack.h"

Stack createStack(void) {
    Stack s;
    s.top = NULL;
    s.size = 0;
    return s;
}

int isEmptyStack(const Stack *s) {
    return s == NULL || s->top == NULL;
}

int push(Stack *s, Packet p) {
    StackNode *node = malloc(sizeof(StackNode));
    if (!node) return 0;
    node->packet = p;
    node->next = s->top;
    s->top = node;
    s->size++;
    return 1;
}

int pop(Stack *s, Packet *out) {
    if (isEmptyStack(s)) return 0;
    StackNode *node = s->top;
    if (out) *out = node->packet;
    s->top = node->next;
    free(node);
    s->size--;
    return 1;
}

int topStack(const Stack *s, Packet *out) {
    if (isEmptyStack(s)) return 0;
    if (out) *out = s->top->packet;
    return 1;
}

void destroyStack(Stack *s) {
    while (!isEmptyStack(s)) pop(s, NULL);
}
