#include <stdlib.h>
#include "queue.h"

int push(Queue* queue, int new_inf){
    Elem* p = malloc(sizeof(Elem)); 

    if(p == NULL){
        return 1;
    }
    p->inf = new_inf;
    p->link = NULL;

    if(queue->BegQ == NULL){
        queue->BegQ = p;
        queue->EndQ = p;
        return 0;
    }

    queue->EndQ->link = p;
    queue->EndQ = p;

    return 0;
  
}

int pop(Queue* queue, int* error){
    Elem* p = queue->BegQ;
    int result;
    
    if(p == NULL){
        *error = 1;
        return 1;
    }
    
    *error = 0;
    result = p->inf;

    queue->BegQ = p->link;
    if(queue->BegQ == NULL){
        queue->EndQ = NULL;
    }
    
    free(p);

    return result;
}

void clearQueue(Queue *queue){
    int error = 0;
    while(!error){
        pop(queue, &error);
    }
}

int MergeQueue(Queue* queue_from,Queue* queue_to){
    int error = 0;
    int current_inf;
    while(1){
        current_inf = pop(queue_from, &error);
        if(error){
            break;
        }

        if(push(queue_to,current_inf)){
            return 1;
        }  
        
    }

    return 0;
}
