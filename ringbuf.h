typedef struct {
    int *data;
    int capacity;
    int head; // next write
    int tail; // next read
    int size; // or derive full/empty another way
} RingBuffer;

void init(RingBuffer* buffer, int capacity);
char* push(RingBuffer* bufer, int value);
char* pop(RingBuffer* buffer, int* out);
bool is_empty(RingBuffer* buffer);
bool is_full(RingBuffer* buffer);
