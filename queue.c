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

    if(queue->BegQ == NULL && queue->EndQ == NULL){
        queue->BegQ = p;
        queue->EndQ = p;
        return 0;
    } 

    queue->EndQ->link = p;
    queue->EndQ = p;
    return 0;  
}

int pop(Queue* queue){
    if(queue->BegQ == NULL){
        return 1;
    }

    Elem* p = queue->BegQ;
    queue->BegQ = queue->BegQ->link;

    if(queue->BegQ == NULL){
        free(p);
        queue->EndQ = NULL;
        return 0;
    }

    free(p);
    return 0;
}
int front(Queue* queue, int* val){
    if(queue->BegQ == NULL){
        return 1;
    }

    *val = queue->BegQ->inf;
    return 0;
}
void printQueue(Queue* queue){
    Elem* p = queue->BegQ;

    while(p != NULL){     
        printf("%d ",p->inf);
        p = p->link;
    }

    printf("\n");
}

int editQueue(Queue* queue, int index, int new_inf){
    int count = 1;
    Elem* p = queue->BegQ;
    
    while(count < index && p != NULL){      
        p = p->link;
        count++;
    }

    if(p == NULL || count != index){
        return 1;
    }

    p->inf = new_inf;
    return 0;
}

void clearQueue(Queue *queue){
    while(queue->BegQ != NULL){
        pop(queue);
    }
}