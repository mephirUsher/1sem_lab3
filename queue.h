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
int pop(Queue* queue, int* value);
int PushElem(Queue* queue, Elem* new_elem);
Elem* PopElem(Queue* queue);
void printQueue(Queue* queue);
int editQueue(Queue* queue, int index, int new_inf);
void clearQueue(Queue *queue);
int SizeQueue(Queue* queue);



