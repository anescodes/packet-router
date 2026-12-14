#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "data_structures/stack.h"

static Packet mk(int id) { Packet p = { id, 1, "x" }; return p; }

int main(void) {
    Stack s = createStack();
    Packet out;
    assert(isEmptyStack(&s));
    assert(!pop(&s, &out));            /* pop on empty fails */
    assert(!topStack(&s, &out));

    push(&s, mk(1)); push(&s, mk(2)); push(&s, mk(3));
    assert(s.size == 3);
    assert(topStack(&s, &out) && out.id == 3);
    assert(s.size == 3);               /* peek doesn't remove */

    assert(pop(&s, &out) && out.id == 3);   /* LIFO */
    assert(pop(&s, &out) && out.id == 2);
    assert(pop(&s, &out) && out.id == 1);
    assert(isEmptyStack(&s));

    push(&s, mk(9));
    destroyStack(&s);
    assert(isEmptyStack(&s));
    printf("test_stack: all tests passed\n");
    return 0;
}
