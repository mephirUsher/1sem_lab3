#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

int push(Queue* queue, int new_inf){
    Elem* p = malloc(sizeof(Elem)); 

    if(p == NULL){
        return 1;
    }
    p->inf = new_inf;

    return PushElem(queue, p);  
}

int PushElem(Queue* queue, Elem* new_elem){
    if(new_elem == NULL){
        return 1;
    }
    new_elem->link = NULL;

    if(queue->BegQ == NULL){
        queue->BegQ = new_elem;
        queue->EndQ = new_elem;
        return 0;
    }

    queue->EndQ->link = new_elem;
    queue->EndQ = new_elem;

    return 0;
}

Elem* PopElem(Queue* queue){
    if(queue->BegQ == NULL){
        return NULL;
    }
    Elem* p = queue->BegQ;
    queue->BegQ = p->link;

    if(queue->BegQ == NULL){
        queue->EndQ = NULL;
    }

    p->link = NULL;
    return p;
}

int pop(Queue* queue, int* value){

    Elem* p = PopElem(queue);

    if(p == NULL){
        return 1;
    }

    *value = p->inf;
    free(p);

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
    int value;
    while(queue->BegQ != NULL){
        pop(queue, &value);
    }
}

int SizeQueue(Queue* queue){
    
    int count = 0;
    for(Elem* p = queue->BegQ; p != NULL; p = p->link){
        count++;
    }

    return count;
}