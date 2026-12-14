#ifndef STACK_H
#define STACK_H

#include "domain/packet.h"

typedef struct StackNode {
    Packet packet;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int size;
} Stack;

Stack createStack(void);
int   isEmptyStack(const Stack *s);
int   push(Stack *s, Packet p);          /* 1 = success, 0 = allocation failure */
int   pop(Stack *s, Packet *out);        /* 1 = success, 0 = stack empty        */
int   topStack(const Stack *s, Packet *out); /* peek, does not remove           */
void  destroyStack(Stack *s);

#endif
