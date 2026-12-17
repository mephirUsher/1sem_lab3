#include <stdlib.h>
#include <stdio.h>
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

void printQueue(Queue* queue){
    Elem* p = queue->BegQ;

    while(p != NULL){     
        printf("%d ",p->inf);
        p = p->link;
    }

    printf("\n");
}

void clearQueue(Queue *queue){
    int error = 0;
    while(!error){
        pop(queue, &error);
    }
}

int SizeQueue(Queue* queue){
    int count = 0;
    for(Elem* p = queue->BegQ; p != NULL; p = p->link){
        count++;
    }
    return count;
}