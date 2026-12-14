#include <stdio.h>
#include <assert.h>
#include "data_structures/queue.h"

static Packet mk(int id) { Packet p = { id, 0, "x" }; return p; }

int main(void) {
    Queue q = createQueue();
    Packet out;
    assert(isEmptyQueue(&q));
    assert(!dequeue(&q, &out));        /* dequeue on empty fails */
    assert(!frontQueue(&q, &out));

    enqueue(&q, mk(1)); enqueue(&q, mk(2)); enqueue(&q, mk(3));
    assert(q.size == 3);
    assert(frontQueue(&q, &out) && out.id == 1);

    assert(dequeue(&q, &out) && out.id == 1);   /* FIFO */
    assert(dequeue(&q, &out) && out.id == 2);
    assert(dequeue(&q, &out) && out.id == 3);
    assert(isEmptyQueue(&q));
    assert(q.rear == NULL);            /* rear reset when emptied */

    enqueue(&q, mk(7));                /* reusable after emptying */
    assert(frontQueue(&q, &out) && out.id == 7);
    destroyQueue(&q);
    assert(isEmptyQueue(&q));
    printf("test_queue: all tests passed\n");
    return 0;
}
