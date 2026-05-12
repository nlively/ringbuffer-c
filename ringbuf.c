#include <stdio.h>
#include <stdlib.h>
#include "ringbuf.h"

void init(RingBuffer* buffer, int capacity) {
    buffer->data = malloc(sizeof(int) * capacity);
}


int main() {

}