typedef struct elem
{
    struct elem* link;
    int inf;
} Elem;

typedef struct Queue{
    Elem* BegQ;
    Elem* EndQ;
} Queue;

int push(Queue* queue, int new_inf);
int pop(Queue* queue, int* error);
void clearQueue(Queue *queue);
int MergeQueue(Queue* queue_from,Queue* queue_to);


