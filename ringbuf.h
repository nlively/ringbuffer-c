typedef struct {
    int *data;
    int capacity;
    int head; // next write
    int tail; // next read
    int size; // or derive full/empty another way
} RingBuffer;

typedef enum {
    RB_PUSH = 0,
    RB_POP
} RingBufferOperation;

typedef enum {
    RB_OK = 0,
    RB_ERR_EMPTY,
    RB_ERR_FULL
} RingBufferResult;

void init(RingBuffer* buffer, int capacity);
RingBufferResult push(RingBuffer* bufer, int value);
RingBufferResult pop(RingBuffer* buffer, int* out);
int is_empty(RingBuffer* buffer);
int is_full(RingBuffer* buffer);
