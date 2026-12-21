#include <stdio.h>
#include "queue.h"
#include "sort.h"


int SelectionSort(Queue* queue){
    Queue temp = {NULL,NULL};
    Queue sorted = {NULL,NULL};
    int min_inf;
    int current_inf;
    int error = 0;
    while(1){
        min_inf = pop(queue, &error);
        if(error){
            break;
        }

        while(1){
            current_inf = pop(queue, &error);
            if(error){
                break;
            }

            if(current_inf < min_inf){
                if(push(&temp, min_inf)){
                    clearQueue(&temp);
                    clearQueue(&sorted);
                    return 1;
                }
                min_inf = current_inf;
                continue;
            }
            if(push(&temp,current_inf)){
                clearQueue(&temp);
                clearQueue(&sorted);
                return 1;
            }
        }
        if(push(&sorted, min_inf)){
            clearQueue(&temp);
            clearQueue(&sorted);
            return 1;
        }
        if(MergeQueue(&temp, queue)){
            clearQueue(&temp);
            clearQueue(&sorted);
            return 1;
        }
        
    }
    if(MergeQueue(&sorted, queue)){
        clearQueue(&sorted);
        return 1;
    }
    return 0;
}


int QuickSort(Queue* queue){
    Queue left = {NULL, NULL};
    Queue right = {NULL, NULL};
    Queue middle = {NULL, NULL};

    int error = 0;
    int error_pop = 0;
    int pivot = pop(queue, &error_pop);
    int current_inf;
    if(error_pop){
        return 0;
    }

    if(push(&middle,pivot)){
        return 1;
    }
    while(1){
        current_inf = pop(queue, &error_pop);
        if(error_pop){
            break;
        }

        if(current_inf < pivot){
            error = push(&left, current_inf);
        } else if(current_inf > pivot){
            error = push(&right, current_inf);
        } else {
            error = push(&middle, current_inf);
        }

        if(error){
            break;
        }
    }   
    if(!error){
        error = QuickSort(&left);
    }
    if(!error){
        error = QuickSort(&right);
    }
    if(!error){
        error = MergeQueue(&left, queue);
    }
    if(!error){
        error = MergeQueue(&middle, queue);
    }
    if(!error){
        error = MergeQueue(&right, queue);
    }

    clearQueue(&left);
    clearQueue(&middle);
    clearQueue(&right);

    return error;

}