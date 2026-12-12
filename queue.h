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
int pop(Queue* queue);
int front(Queue* queue, int* val);
void printQueue(Queue* queue);
int editQueue(Queue* queue, int index, int new_inf);
void clearQueue(Queue *queue);



