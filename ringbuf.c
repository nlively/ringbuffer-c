#include <stdio.h>
#include <stdlib.h>
#include "ringbuf.h"

void init(RingBuffer* buffer, int capacity) {
    buffer->data = malloc(sizeof(int) * capacity);
    buffer->capacity = capacity;
    buffer->head = -1;
    buffer->tail = 0;
    buffer->size = 0;
}

RingBufferResult push(RingBuffer* buffer, int value) {
    if (is_full(buffer) > 0) {
        return RB_ERR_FULL;
    }
    buffer->head = (buffer->head + 1) % buffer->capacity;
    *(buffer->data + buffer->head) = value;
    buffer->size++;

    return RB_OK;
}

RingBufferResult pop(RingBuffer* buffer, int* out) {
    if (is_empty(buffer) > 0) {
        return RB_ERR_EMPTY;
    }

    *out = *(buffer->data + buffer->tail);
    buffer->tail = (buffer->tail + 1) % buffer->capacity;
    buffer->size--;

    printf("popped value %d, buffer size is now %d\n", *out, buffer->size);

    return RB_OK;
}


int is_full(RingBuffer* buffer) {
    return (buffer->size >= buffer->capacity) ? 1 : 0;
}

int is_empty(RingBuffer* buffer) {
    return (buffer->size == 0) ? 1 : 0;
}

void dump(RingBuffer* buffer) {
    printf("RingBuffer.dump()\n");
    printf(
        "head: %d\ntail: %d\ncapacity: %d\nsize: %d\n",
        buffer->head,
        buffer->tail,
        buffer->capacity,
        buffer->size
    );
}

void process_result(RingBufferOperation o, RingBufferResult r) {
    char* operation;

    switch(o) {
        case RB_POP:
        operation = "pop";
        break;
        case RB_PUSH:
        operation = "push";
        break;
        default:
        operation = "unkown";
    }

    switch(r) {
        case RB_OK:
        break;
        case RB_ERR_EMPTY:
        printf("%s operation failed: ring buffer empty\n", operation);
        exit(1);
        break;
        case RB_ERR_FULL:
        printf("%s operation failed: ring buffer full\n", operation);
        exit(1);
        break;
        default:
        printf("%s operation failed: unknown error\n", operation);
        exit(1);
    }
}

int main() {
    printf("ringbuffer demonstration\n");

    RingBuffer* buffer = malloc(sizeof(RingBuffer));
    init(buffer, 4);

    RingBufferResult r;

    r = push(buffer, 1);
    process_result(RB_PUSH, r);
    r = push(buffer, 2);
    process_result(RB_PUSH, r);
    r = push(buffer, 3);
    process_result(RB_PUSH, r);

    dump(buffer);

    int out;
    r = pop(buffer, &out);
    process_result(RB_POP, r);

    r = push(buffer, 4);
    process_result(RB_PUSH, r);

    r = pop(buffer, &out);
    process_result(RB_POP, r);

    r = pop(buffer, &out);
    process_result(RB_POP, r);

    r = pop(buffer, &out);
    process_result(RB_POP, r);

    dump(buffer);

    for (int i = 0; i < 5; i++) {
        r = push(buffer, i);
        if (r == RB_ERR_FULL) {
            printf("buffer full, i is %d\n", i);
        }
    }

    dump(buffer);

    for (int i = 0; i < 5; i++) {
        int out;
        r = pop(buffer, &out);
        if (r == RB_ERR_EMPTY) {
            printf("buffer empty, i is %d\n", i);
        }
    }

    dump(buffer);
}